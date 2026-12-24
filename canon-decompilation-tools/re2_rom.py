"""re2_rom - Resident Evil 2 (N64)'s ROM: its code, every piece of it, mapped and decompressed.

    python canon-decompilation-tools/re2_rom.py inventory [ROM]    every code piece, measured
    python canon-decompilation-tools/re2_rom.py unpack [ROM] OUTDIR each piece decompressed to OUTDIR
    python canon-decompilation-tools/re2_rom.py patchdiff N [K]     second-slot record N against its
                                                                   overlay: the first K changed words

ROM defaults to baserom.us.z64 in the repository root. The layout, as the game's own code reads it:
  - boot, stored as it runs: ROM 0x1000 to 0x14420, for RAM 0x80000480;
  - gOverlayTable, inside boot at ROM 0x12CD0: "OVERLAYTABLENUMC", then a record of four words an overlay: its cartridge
    address, its size there, the RAM it takes, from and to. Record 0x43 ends it, and says where the asset files start;
  - overlays 1-38, zlib streams (6, 8 and 9 are empty; rom_inflate, monitor.cpp; Inflater::inflate_all, inflater.cpp);
  - records 39-66, no code of their own: the bytes to change in overlays 11-38, the enemies', once one is unpacked, to run it in
    the second slot (Em_bin_load, em_set.cpp);
  - the asset files: asset_directory says how they are laid out.
inventory reads every word of every piece (rabbitizer) and counts the code: words that decode as
valid instructions in runs, `jr $ra` returns, and `addiu $sp, $sp, -n` prologues (how GCC
opens a function that needs a stack frame).

    python canon-decompilation-tools/re2_rom.py splat [ROM]          code.bin, and re2.us.yaml and the symbol
                                                                   files written again from IDA's exports of
                                                                   the pieces, which a clone does not have and
                                                                   does not need: use codebin
    python canon-decompilation-tools/re2_rom.py codebin [ROM]        baserom/code.bin: boot and every
                                                                   deflate overlay, one after another

    python canon-decompilation-tools/re2_rom.py roomfiles KIND [ROM] the files the room loader's KIND
                                                                   table names (rid, flr, sca, blk, ...):
                                                                   id, size, first words
    python canon-decompilation-tools/re2_rom.py extract DIR [ROM]    every file of the cartridge in a real
                                                                   format, written to DIR
    python canon-decompilation-tools/re2_rom.py pack DIR [ROM]       each file made again from DIR and
                                                                   compared with the ROM's
    python canon-decompilation-tools/re2_rom.py romcheck [DIR]       build/re2.us.z64 made from build/ and DIR
                                                                   (build/assets_re2), compared with the ROM
    python canon-decompilation-tools/re2_rom.py files PIECE         the piece's source files: text
                                                                   boundaries (the nop padding after
                                                                   a function's end) and the rodata
                                                                   range each file's functions use (reads
                                                                   renames.txt, a file of `old new` names)

Changelog: first public release (2026-12-24). Earlier history is kept privately.
"""

import bisect
import ctypes
import functools
import os
import re
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = 0x12CD0
MAGIC = b"OVERLAYTABLENUMC"
BOOT_END = 0x14420  # RAM 0x800138A0, where entry.s starts clearing: the end of boot's .data
BOOT_VRAM = 0x80000480


def read_rom(path=None):
    with open(path or os.path.join(ROOT, "baserom.us.z64"), "rb") as f:
        rom = f.read()
    if rom[:4] != b"\x80\x37\x12\x40":
        sys.exit("re2_rom: not a big-endian .z64")
    return rom


def unzip(rom, off, size):
    """What the zlib stream of size bytes at off unpacks to (rom_inflate, Inflater::inflate_all), or None when there is
    none: an empty record, or one of the second slot's patches."""
    try:
        return zlib.decompress(rom[off:off + size])
    except zlib.error:
        return None


def overlay_data(rom, n):
    """(overlay n unpacked, the address it runs at)."""
    _, off, size, load, _ = next(o for o in overlays(rom) if o[0] == n)
    return unzip(rom, off, size), load


def overlays(rom):
    """[(number, ROM offset, packed size, RAM start, RAM end)]: gOverlayTable's records but the last, ASSET_SLOT."""
    if rom[TABLE:TABLE + 16] != MAGIC:
        sys.exit(f"re2_rom: no overlay table at 0x{TABLE:X}")
    out = []
    for n in range(1, ASSET_SLOT):
        cart, size, start, end = struct.unpack_from(">4I", rom, TABLE + 16 * n)
        out.append((n, cart & 0x0FFFFFFF, size, start, end))
    return out


ASSET_SLOT = 0x43  # gOverlayTable's last record: its cartridge address is where the asset files start
def asset_directory(rom):
    """(where the asset files start, how many slots, the date in the header, [(number, ROM offset, stored size, kind,
    unpacked size)]). As asset_load_directory reads it: 0x28 bytes, the first word the count and a line of text at +8, then
    two words a file, its offset and size. After each file, its size made even, stand two words: how it is packed, in the
    first halfword (Cd_read's switch), and its size unpacked (asset_get_decoded_size)."""
    base = struct.unpack_from(">I", rom, TABLE + 16 * ASSET_SLOT)[0] & 0x0FFFFFFF
    count = struct.unpack_from(">I", rom, base)[0]
    date = rom[base + 8:rom.index(b"\n", base + 8)].decode("ascii")
    files = []
    for n in range(count):
        offset, size = struct.unpack_from(">II", rom, base + 0x28 + 8 * n)
        if size:  # Cd_read returns 0 for an empty slot
            at = base + offset
            kind, unpacked = struct.unpack_from(">HxxI", rom, at + size + size % 2)
            files.append((n, at, size, kind, unpacked))
    return base, count, date, files


def rle_decode(data, unit):
    """rle_decode_u8 and rle_decode_u16 (asset_load.cpp), unit 1 and 2: a signed count before each run, n > 0 for n items as
    they stand, n < 0 for the next item -n times, 0 for the end."""
    def count(at):
        return int.from_bytes(data[at:at + unit], "big", signed=True)

    out, at = [], 0
    while n := count(at):
        first = at + unit
        at = first + unit * max(n, 1)
        out.append(data[first:at] * max(-n, 1))
    return b"".join(out)


def asset_decode(rom, at, size, kind):
    """A file unpacked, by Cd_read's switch."""
    if kind == 1:
        return rom[at:at + size]
    if kind in (2, 4):
        return rle_decode(rom[at:at + size], kind // 2)
    if kind == 16:
        return unzip(rom, at, size)
    sys.exit(f"re2_rom: a file packed as {kind}, which the cartridge never uses")


class ZStream(ctypes.Structure):
    """zlib's z_stream as MSYS2's 64-bit gcc lays it out (a long is 8 bytes)."""
    _fields_ = [("next_in", ctypes.c_char_p), ("avail_in", ctypes.c_uint), ("total_in", ctypes.c_uint64),
                ("next_out", ctypes.c_void_p), ("avail_out", ctypes.c_uint), ("total_out", ctypes.c_uint64),
                ("rest", ctypes.c_uint64 * 8)]  # msg, state, the allocators, data_type, adler, reserved


@functools.lru_cache(None)
def zlib_104():
    import canon
    path = os.path.join(canon.VENDOR, "zlib-1.0.4", "zlib104.dll")
    if not os.path.isfile(path):
        sys.exit(f"re2_rom: {path} is missing: run canon.py setup")
    return ctypes.CDLL(path)


def zlib_pack(data):
    """data as the game's packer deflated it: zlib 1.0.4 at level 9 with a 16 KB window
    (the game's zlib has MAX_WBITS 14). A later zlib ends its blocks elsewhere."""
    lib, z = zlib_104(), ZStream()
    out = ctypes.create_string_buffer(len(data) + len(data) // 100 + 64)
    z.next_in, z.avail_in, z.next_out, z.avail_out = data, len(data), ctypes.addressof(out), len(out)
    if lib.deflateInit2_(ctypes.byref(z), 9, 8, 14, 8, 0, b"1.0.4", ctypes.sizeof(z)) or lib.deflate(ctypes.byref(z), 4) != 1:
        sys.exit("re2_rom: zlib 1.0.4's deflate failed")
    n = z.total_out
    lib.deflateEnd(ctypes.byref(z))
    return out.raw[:n]


def rle_encode(data, unit):
    """The game's run-length code, encoded: two or more equal units make a run, the rest are literals, a 0 control ends it."""
    out, i, n = bytearray(), 0, len(data) // unit
    cell = [data[k * unit:(k + 1) * unit] for k in range(n)]
    most = 0x7F if unit == 1 else 0x7FFF
    while i < n:
        j = i + 1
        if j < n and cell[j] == cell[i]:
            while j < n and j - i < most and cell[j] == cell[i]:
                j += 1
            out += (i - j).to_bytes(unit, "big", signed=True) + cell[i]
        else:
            while j < n and j - i < most and not (j + 1 < n and cell[j + 1] == cell[j]):
                j += 1
            out += (j - i).to_bytes(unit, "big") + data[i * unit:j * unit]
        i = j
    return bytes(out) + bytes(unit)


def store(data, kind):
    """A file's data as the cartridge holds it: as it is (kind 1), deflated (0x10), or run-length coded by bytes (2) or by
    halfwords (4)."""
    if kind == 1:
        return data
    return zlib_pack(data) if kind == 0x10 else rle_encode(data, 1 if kind == 2 else 2)


EXT = {"jfif": ".jpg", "mpeg": ".m2v", "texture": ".png", "mask": ".mask.json", "tim": ".png", "text": ".txt", "icon": ".png", "mesh": ".gltf",
       "clips": ".clips.json", "composite": ".composite.json", "movement": ".movement.json", "sabun": ".sabun.json",
       "inittbl": ".inittbl.json", "demo": ".demo.json",
       "script": ".script.json", "rid": ".rid.json", "rvd": ".rvd.json", "lit": ".lit.json",
       "flr": ".flr.json", "sca": ".sca.json", "blk": ".blk.json", "msg": ".msg.json", "edt": ".edt.json", "song": ".song.json",
       "animlist": ".animlist.json", "slots": ".slots.json",
       "esp": ".esp.json", "sampledir": ".sampledir.json", "sndproj": ".sndproj.json",
       "sndpool": ".sndpool.json", "idkind": ".idkind.json", "fb": ".png", "scroll": ".png"}


# The lists of the pages of the files the player reads (file_load_text, st_sub02.cpp): gFilePageTexts, gExFilePageTexts
PAGE_LISTS = 0x8012FC60, 0x8012FD64
# "MAIL TO THE CHIEF" a second time, its title and one page, which neither table names: entry 6 of gFilePageTexts is entry 5's list
UNLISTED_PAGES = {0x874, 0x875}


def page_ids(rom):
    """The ids both tables' lists name: the lists stand one after another, up to the table of pointers to them."""
    o1, load = overlay_data(rom, 1)
    ids = set()
    for table in PAGE_LISTS:
        first = struct.unpack_from(">I", o1, table - load)[0]
        ids |= set(struct.unpack_from(f">{(table - first) // 2}H", o1, first - load))
    return ids - {0}


def _png_chunk(kind, body):
    return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body) & 0xFFFFFFFF)


# A texture's format (TexFile, draw_queue.cpp's draw_queued_nodes): (palette colours, bits a texel, what the texels are). The
# game takes any other as 16-bit RGBA; no file has one.
TEX_FORMATS = {1: (16, 4, "CI"), 7: (16, 4, "CI"), 2: (256, 8, "CI"), 8: (256, 8, "CI"), 5: (0, 32, "RGBA"), 6: (0, 4, "IA"),
               9: (0, 8, "IA")}


def texture_dims(data):
    """(width, height, TEX_FORMATS' row) of a texture file: BE1E, width, height, a halfword, the format, then from 0x10 the
    palette and the texels, rows of whole bytes, which fill it exactly; or None."""
    if data[:2] != b"\xbe\x1e" or len(data) < 16:
        return None
    width, height, _, fmt = struct.unpack_from(">4H", data, 2)
    row = TEX_FORMATS.get(fmt)
    if not row or not width * height or width * row[1] % 8 or len(data) != 16 + 2 * row[0] + width * height * row[1] // 8:
        return None
    return width, height, row


def ia4_to_ia8(texels):
    """4-bit intensity and alpha (three bits and one) as PNG's 8-bit grey and alpha."""
    return bytes(v for t in texels for n in (t >> 4, t & 15) for v in ((n >> 1) * 0x49 >> 1, 255 * (n & 1)))


def texture_to_png(data):
    """A texture file as a PNG the way the game draws it: indexed with its palette, RGBA, or grey and alpha. The file's 16-byte
    head is in the text chunk 're2tex'."""
    w, h, (colours, bits, what) = texture_dims(data)
    head, texels = data[:16].hex(), data[16 + 2 * colours:]
    if what == "CI":
        return png_indexed(w, h, struct.unpack_from(f">{colours}H", data, 16), texels, b"re2tex", head, bits)
    if what == "IA":
        if bits == 8:
            texels = bytes(v for t in texels for v in ((t >> 4) * 17, (t & 15) * 17))
        else:
            texels = ia4_to_ia8(texels)
    return png_file(w, h, 8, 6 if what == "RGBA" else 4, texels, b"re2tex", head)


def png_rows(png):
    """(chunks by kind, the image's rows unfiltered) of a PNG of up to 8 bits a channel, any colour type, not interlaced (any
    filter, any IDAT split). Of the text chunks only extract's own is kept."""
    at, chunks = 8, {}
    idat = b""
    while at < len(png):
        n = struct.unpack_from(">I", png, at)[0]
        kind, body = png[at + 4:at + 8], png[at + 8:at + 8 + n]
        if kind == b"IDAT":
            idat += body
        elif kind != b"tEXt" or body.startswith(b"re2"):
            chunks[kind] = body
        at += 12 + n
    w, h, bits, ctype, _, _, interlaced = struct.unpack(">IIBBBBB", chunks[b"IHDR"])
    if interlaced or bits > 8:
        raise ValueError("the PNG is interlaced or has 16 bits a channel; save it plain, at 8 bits")
    ch = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    raw, bpp = zlib.decompress(idat), max(1, bits * ch // 8)
    rowbytes = (w * bits * ch + 7) // 8
    if len(raw) != h * (rowbytes + 1):
        raise ValueError(f"the PNG is damaged: {len(raw)} bytes of picture where {w}x{h} takes {h * (rowbytes + 1)}")
    rows, prev = [], bytes(rowbytes)
    for y in range(h):
        f, line = raw[y * (rowbytes + 1)], bytearray(raw[y * (rowbytes + 1) + 1:(y + 1) * (rowbytes + 1)])
        for x in range(rowbytes if f else 0):  # PNG's five filters
            a = line[x - bpp] if x >= bpp else 0
            b, c = prev[x], prev[x - bpp] if x >= bpp else 0
            if f == 1:
                line[x] = (line[x] + a) & 255
            elif f == 2:
                line[x] = (line[x] + b) & 255
            elif f == 3:
                line[x] = (line[x] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(bytes(line))
        prev = line
    return chunks, rows


PNG_COLOURS = {0: "grey", 2: "RGB", 3: "with a palette", 4: "grey and alpha", 6: "RGBA"}


def png_must_be(chunks, w, h, bits, ctype):
    """An error unless the PNG still has the size and the kind of colour the game's file has."""
    say = lambda s: f"{s[0]}x{s[1]}, {s[2]} bits, {PNG_COLOURS[s[3]]}"
    is_now = struct.unpack_from(">IIBB", chunks[b"IHDR"])
    if is_now != (w, h, bits, ctype):
        raise ValueError(f"the PNG is {say(is_now)}; it has to be {say((w, h, bits, ctype))}")


def plte_words(chunks, count):
    """count RGBA5551 words from a PNG's PLTE and tRNS (8 -> 5 bits; alpha bit = tRNS nonzero). An editor may have cut either
    short: black, and not transparent, from there on."""
    plte, trns = chunks[b"PLTE"].ljust(3 * count, b"\0"), chunks.get(b"tRNS", b"").ljust(count, b"\xff")
    out = b""
    for k in range(count):
        r, g, bb = plte[3 * k] >> 3, plte[3 * k + 1] >> 3, plte[3 * k + 2] >> 3
        out += struct.pack(">H", r << 11 | g << 6 | bb << 1 | (1 if trns[k] else 0))
    return out


def png_to_texture(chunks, rows, text):
    """The texture file from texture_to_png's PNG."""
    head = bytes.fromhex(text)
    width, height, _, fmt = struct.unpack_from(">4H", head, 2)
    colours, bits, what = TEX_FORMATS[fmt]
    png_must_be(chunks, width, height, *{"CI": (bits, 3), "RGBA": (8, 6), "IA": (8, 4)}[what])
    texels = b"".join(rows)
    if what == "IA" and bits == 8:
        texels = bytes(g & 0xF0 | a >> 4 for g, a in zip(texels[::2], texels[1::2]))
    elif what == "IA":
        fours = [g >> 5 << 1 | a >> 7 for g, a in zip(texels[::2], texels[1::2])]
        texels = bytes(a << 4 | b for a, b in zip(fours[::2], fours[1::2]))
    return head + (plte_words(chunks, colours) if colours else b"") + texels


def png_file(w, h, bits, ctype, pixels, key, text, *more):
    """A PNG of rows as they stand, text in the text chunk key, more chunks before the picture."""
    row = len(pixels) // h
    raw = b"".join(b"\0" + pixels[y * row:(y + 1) * row] for y in range(h))
    return (b"\x89PNG\r\n\x1a\n" + _png_chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, bits, ctype, 0, 0, 0)) + b"".join(more)
            + _png_chunk(b"tEXt", key + b"\0" + text.encode()) + _png_chunk(b"IDAT", zlib.compress(raw, 9))
            + _png_chunk(b"IEND", b""))


def png_indexed(w, h, words, idx, key, text, bits=8):
    """An indexed PNG of idx (w*h bytes, or w*h/2 at 4 bits, high nibble first) drawn with the
    RGBA5551 words, text in tEXt KEY."""
    e = lambda v: (v << 3) | (v >> 2)
    return png_file(w, h, bits, 3, idx, key, text,
                    _png_chunk(b"PLTE", b"".join(bytes((e(c >> 11 & 31), e(c >> 6 & 31), e(c >> 1 & 31))) for c in words)),
                    _png_chunk(b"tRNS", bytes(255 if c & 1 else 0 for c in words)))


def tim_dims(data):
    """(width, height, palettes, bits a texel, colours) of an image as tim_load (prim_draw.cpp) takes it, or None unless its
    texels and palettes fill the file: TexImageHeader's five words, format, width, height, colours, palettes."""
    if len(data) < 0x14:
        return None
    fmt, w, h, colours, palettes = struct.unpack_from(">5I", data)
    bits = 4 if fmt == 0 or fmt & 0xFF == 0xFF else 8
    size = w * h * bits // 8
    if colours != 1 << bits or not size or not palettes or len(data) != 0x14 + size + 2 * colours * palettes:
        return None
    return w, h, palettes, bits, colours


def tim_to_png(data):
    """Such an image as an indexed PNG in its first palette; its header and all its palettes are in the text chunk 're2tim'."""
    w, h, _, bits, colours = tim_dims(data)
    at = 0x14 + w * h * bits // 8
    words = struct.unpack_from(f">{colours}H", data, at)
    return png_indexed(w, h, words, data[0x14:at], b"re2tim", (data[:0x14] + data[at:]).hex(), bits)


# The items' pictures, 0x4B0 bytes each: gItemIconFiles (status.cpp), and the mix screen's "MIX ITP" with 14 in a file
# (st_sub00.cpp). They are drawn with palette 1 (clut 0x200, st_sub01.cpp) of the status screen, 0x14D0 (Leon's) or 0x14D1
# (Claire's); it is the same in both.
ITEM_ICONS, MIX_ICONS, STATUS_SCREEN = range(0x14D8, 0x1542), 0x14D6, 0x14D0


def icon_palette(screen):
    """Palette 1 of the status screen, 256 RGBA5551 words."""
    w, h = tim_dims(screen)[:2]
    return struct.unpack_from(">256H", screen, 20 + w * h + 512)


def icon_to_png(data, words):
    """Such pictures, one under another, as an indexed PNG in WORDS (icon_palette). The game takes the palette from elsewhere, so the
    text chunk 're2icon' keeps it, after the picture's rows."""
    rows = len(data) // 40
    return png_indexed(40, rows, words, data, b"re2icon", f"{rows} rows, palette 1 of asset 5328: {struct.pack('>256H', *words).hex()}")


def png_to_icon(chunks, rows, text):
    height, was = int(text.split()[0]), bytes.fromhex(text.split(": ")[1])
    png_must_be(chunks, 40, height, 8, 3)
    n = len(chunks[b"PLTE"]) // 3 * 2
    if plte_words(chunks, 256)[:n] != was[:n]:
        raise ValueError("the PNG's palette has changed; the game draws this picture with palette 1 of asset 5328, so its colours have to "
                         "stay, each in its place")
    if max(max(r) for r in rows) >= n // 2:
        raise ValueError("a pixel has a number that is not in the PNG's palette")
    return b"".join(rows)


def png_to_asset(png):
    """The cartridge's bytes from any PNG extract wrote: its text chunk says which kind."""
    chunks, rows = png_rows(png)
    if b"tEXt" not in chunks:
        raise ValueError("the PNG has lost its text chunk 're2...', which extract wrote; the picture alone does not say enough")
    key, text = chunks[b"tEXt"].split(b"\0", 1)
    return {b"re2tex": png_to_texture, b"re2tim": png_to_tim, b"re2icon": png_to_icon,
            b"re2fb": png_to_fb, b"re2scroll": png_to_scroll}[key](chunks, rows, text.decode())


# The options screen's two pictures (Config_lrgb, config.cpp), read to gBgImageBuffer0 and shown as the background
OPTIONS_PICTURES = {0x14CA, 0x14C9}


def fb_to_png(data, w=320, h=240):
    """A w*h picture of RGBA5551 words as an RGBA PNG (5 -> 8 bits, alpha bit 0/255)."""
    e = lambda v: (v << 3) | (v >> 2)
    px = struct.unpack(f">{w * h}H", data)
    rgba = bytes(b for c in px for b in (e(c >> 11 & 31), e(c >> 6 & 31), e(c >> 1 & 31), 255 if c & 1 else 0))
    return png_file(w, h, 8, 6, rgba, b"re2fb", "RGBA5551")


SCROLL_TABLE = 0x80171C34  # ovl007: 9 records (asset id, rows, kind) credits_scroll draws
SCROLL_ROW = {0: 40, 1: 960}  # kind: bytes a 320-pixel row (credits_line_from_bits 1 bit, credits_line_from_rgb RGB)
BIT_REV = bytes(int(f"{b:08b}"[::-1], 2) for b in range(256))


def scroll_images(rom):
    """{asset id: (rows, kind)} of SCROLL_TABLE's records with an asset."""
    o7, load = overlay_data(rom, 7)
    recs = [struct.unpack_from(">3I", o7, SCROLL_TABLE - load + 12 * k) for k in range(9)]
    return {i: (rows, kind) for i, rows, kind in recs if i}


def scroll_to_png(data, kind):
    """A kind 0 (1 bit, low bit first) or kind 1 (RGB) scrolling image as a 320-wide PNG; its text chunk keeps the kind and
    the rows, which ending.cpp's table says too."""
    pixels, rows = data.translate(BIT_REV) if kind == 0 else data, len(data) // SCROLL_ROW[kind]
    return png_file(320, rows, *((1, 0) if kind == 0 else (8, 2)), pixels, b"re2scroll", f"{kind} {rows}")


def png_to_scroll(chunks, rows, text):
    kind, height = text.split()
    png_must_be(chunks, 320, int(height), *((1, 0) if kind == "0" else (8, 2)))
    data = b"".join(rows)
    return data.translate(BIT_REV) if kind == "0" else data


def png_to_fb(chunks, rows, _):
    png_must_be(chunks, 320, 240, 8, 6)
    return b"".join(struct.pack(">H", r[x] >> 3 << 11 | r[x + 1] >> 3 << 6 | r[x + 2] >> 3 << 1 | r[x + 3] >> 7)
                    for r in rows for x in range(0, len(r), 4))


def png_to_tim(chunks, rows, text):
    """The image from tim_to_png's PNG, the PNG's palette its first. The pixels are drawn with the others too, so when there are
    others a colour may be changed but not moved."""
    keep = bytes.fromhex(text)
    w, h, colours, palettes = struct.unpack_from(">4I", keep, 4)
    png_must_be(chunks, w, h, 4 if colours == 16 else 8, 3)
    now, was = plte_words(chunks, colours), keep[20:20 + 2 * colours]
    if palettes > 1 and palette_moved(chunks, now, was):
        raise ValueError(f"the PNG's palette is in another order; the game draws this picture with {palettes} palettes, so each colour "
                         "has to stay in its place")
    return keep[:20] + b"".join(rows) + now + keep[20 + 2 * colours:]


def palette_moved(chunks, now, was):
    """True when a colour of NOW, a PNG's palette, is not WAS's at its place but at another."""
    now, was = (struct.unpack(f">{len(b) // 2}H", b) for b in (now[:len(chunks[b"PLTE"]) // 3 * 2], was))
    return any(a != b and a in was for a, b in zip(now, was))


SND_SMPDIR, SND_SAMPLES = 1982, 1983  # Snd_sys_init's "SND_SMPDIR", and the samples it says the places of (gSndSampleRomAddr)


def adpcm_rows(book):
    """A predictor's 16 coefficients (two rows of 8) as the mixer lines them up: per sample, what the two samples before the
    group count for, and each residual of the group up to its own, which counts whole (0x800)."""
    far, near = book[:8], book[8:]
    return [(far[k], near[k], *reversed(near[:k]), 0x800) for k in range(8)]


def adpcm_decode(enc, count):
    """MusyX's ADPCM as the mixer's microcode decodes it (rsp/sndMixer, 0x04001A18-0x04001CA0). First 8 predictors, two rows
    of 8 coefficients each. Then 40 bytes for two runs of 32 samples: each run's first two samples as they are, then for each
    a byte (predictor, shift) and 30 residuals of 4 bits. A residual is the top 4 bits of a halfword, shifted right. The
    samples come in groups of 6, 8, 8 and 8, each from the last two samples of the group before."""
    from operator import mul
    books = [adpcm_rows(struct.unpack_from(">16h", enc, 32 * p)) for p in range(8)]
    out = []
    for at in range(256, len(enc) - 39, 40):
        for run in (0, 1):
            far, near = struct.unpack_from(">2h", enc, at + 4 * run)
            out += (far, near)
            head, *codes = enc[at + 8 + 16 * run:at + 24 + 16 * run]
            rows, shift = books[head >> 4], head & 15
            residuals = [((n ^ 8) - 8 << 12) >> shift for b in codes for n in (b >> 4, b & 15)]
            for start, size in ((0, 6), (6, 8), (14, 8), (22, 8)):
                group = (far, near, *residuals[start:start + size])
                for row in rows[:size]:
                    s = sum(map(mul, row, group)) >> 11
                    out.append(-0x8000 if s < -0x8000 else 0x7FFF if s > 0x7FFF else s)
                far, near = out[-2:]
    return out[:count]


def wav_with(pcm, rate, enc):
    """A mono 16-bit WAV of pcm, with an 're2a' chunk carrying the encoded bytes."""
    data = struct.pack(f"<{len(pcm)}h", *pcm)
    fmt = struct.pack("<HHIIHH", 1, 1, rate, rate * 2, 2, 16)
    body = b"WAVE" + b"fmt " + struct.pack("<I", 16) + fmt + b"data" + struct.pack("<I", len(data)) + data
    body += b"re2a" + struct.pack("<I", len(enc)) + enc + (b"\0" if len(enc) & 1 else b"")
    return b"RIFF" + struct.pack("<I", len(body)) + body


def wav_re2a(wav):
    at = 12
    while at + 8 <= len(wav):
        kind, n = wav[at:at + 4], struct.unpack_from("<I", wav, at + 4)[0]
        if kind == b"re2a":
            return wav[at + 8:at + 8 + n]
        at += 8 + n + (n & 1)
    raise ValueError("no re2a chunk")


def sample_wav(job):
    """(path, encoded sample, how many samples, rate): the WAV written there."""
    path, enc, length, rate = job
    with open(path, "wb") as f:
        f.write(wav_with(adpcm_decode(enc, length), rate, enc))


def samples_to_folder(data, directory, folder):
    """The sample data as FOLDER/head.bin (what stands before the first sample) and a WAV a sample, in the order of the data:
    sNNNN_ID.wav, cut where the next one starts. True when the files give the data back."""
    import json
    rows = sorted(json.loads(sampledir_to_json(directory))["samples"], key=lambda r: r["offset"])
    ends = [r["offset"] for r in rows[1:]] + [len(data)]
    os.makedirs(folder, exist_ok=True)
    with open(os.path.join(folder, "head.bin"), "wb") as f:
        f.write(data[:rows[0]["offset"]])
    jobs = [(os.path.join(folder, f"s{k:04d}_{r['id']}.wav"), data[r["offset"]:end], r["length"], r["rate"])
            for k, (r, end) in enumerate(zip(rows, ends))]
    in_parallel(sample_wav, jobs)
    return folder_to_samples(folder) == data


def folder_to_samples(folder):
    """head.bin, then each WAV's re2a chunk, in file order."""
    with open(os.path.join(folder, "head.bin"), "rb") as f:
        data = f.read()
    for w in sorted(n for n in os.listdir(folder) if n.endswith(".wav")):
        with open(os.path.join(folder, w), "rb") as f:
            data += wav_re2a(f.read())
    return data


def in_parallel(work, jobs):
    """[work(job)] by three processes, or by this one where none can be started."""
    try:
        import multiprocessing
        with multiprocessing.Pool(3) as pool:
            return pool.map(work, jobs, chunksize=4)
    except (ImportError, OSError):
        return [work(j) for j in jobs]


GSM_STREAMS = 1979  # snd_gsm.c's table of streams: Snd_sys_init gives its cartridge address to snd_gsm_open_table


def gsm_streams(data):
    """[(table word, the stream's bytes)] of GSM_STREAMS, or None unless the count, the table and the
    streams (each "MORT" with its size in words at +8, back to back from the table's end) fill it."""
    if len(data) < 4:
        return None
    n = struct.unpack_from(">I", data, 0)[0]
    if not 0 < n < 0x10000 or 4 + 4 * n > len(data):
        return None
    words = struct.unpack_from(f">{n}I", data, 4)
    at, out = 4 + 4 * n, []
    for w in words:
        if w & 0xFFFFFF != at or data[at:at + 4] != b"MORT":
            return None
        size = 4 * struct.unpack_from(">I", data, at + 8)[0]
        if size < 12 or at + size > len(data):
            return None
        out.append((w, data[at:at + size]))
        at += size
    return out if at == len(data) else None


# GSM 06.10 full-rate speech, the voice clips' codec. Written from the game's own decoder as this repository has it
# (src/gsm_decode.c, src/gsm_synthesis.s), some of its routines joined into one; the names, the table of the log-area
# ratios' steps and the exponent of xmaxc are the recommendation's, as libgsm has them (LICENSES/gsm).
GSM_LARC_BITS = (6, 6, 5, 5, 4, 4, 3, 3)


GSM_LAR_STEPS = ((0, -32, 13107), (0, -32, 13107), (2048, -16, 13107), (-2560, -16, 13107),  # B, MIC, INVA
                 (94, -8, 19223), (-1792, -8, 17476), (-341, -4, 31454), (-1144, -4, 29708))


GSM_QLB = (3277, 11469, 21299, 32767)


def _s16(x):
    return ((x + 0x8000) & 0xFFFF) - 0x8000


def gsm_mult_r(a, b):
    return (a * b + 0x4000) >> 15


def gsm_exp_mant(xmaxc):
    """APCM_quantization_xmaxc_to_exp_mant; the game has the first eight in gXmaxcExpMantTable."""
    exp = (xmaxc >> 3) - 1 if xmaxc > 15 else 0
    mant = xmaxc - (exp << 3)
    if mant == 0:
        return -4, 7
    while mant <= 7:
        mant = mant << 1 | 1
        exp -= 1
    return exp, mant - 8


class GsmState:
    """The game's GsmSlot, as far as the decoder uses it: the variables of the recommendation."""

    def __init__(self):
        self.drp = [0] * 160  # drp[-120..39]
        self.v = [0] * 8
        self.msr = 0
        self.nrp = 40
        self.LARpp = [[0] * 8, [0] * 8]
        self.j = 0


def gsm_rpe_decoding(xmaxc, Mc, xMc):
    """Gsm_RPE_Decoding: the 13 pulses scaled back and set on their grid, 40 samples."""
    exp, mant = gsm_exp_mant(xmaxc)
    fac, shift = 0x47FF + (mant << 11), 6 - exp
    half = 1 << (shift - 1) if shift else 0
    erp = [0] * 40
    erp[Mc:Mc + 39:3] = [_s16((gsm_mult_r(((x << 1) - 7) << 12, fac) + half) >> shift) for x in xMc]
    return erp


def gsm_long_term_synthesis(state, Nc, bc, erp):
    """Gsm_Long_Term_Synthesis_Filtering: drp moved down by a sub-frame, the new one its echo Nr back plus erp."""
    if 40 <= Nc <= 120:
        state.nrp = Nc
    brp, Nr, drp = GSM_QLB[bc], state.nrp, state.drp
    del drp[:40]
    for e in erp:  # Nr is 40 or more: every sample read is an older one
        drp.append(_s16(e + gsm_mult_r(brp, drp[-Nr])))


def gsm_larp_to_rp(LARp):
    """LARp_to_rp: a log-area ratio as a reflection coefficient, in three straight pieces."""
    size = abs(LARp)
    if size < 11059:
        size <<= 1
    elif size < 20070:
        size += 11059
    else:
        size = min((size >> 2) + 26112, 32767)
    return size if LARp >= 0 else -size


def gsm_short_term_filter(state, wt):
    """Gsm_Short_Term_Synthesis_Filter: the frame's 160 samples through the lattice, in four parts: 0-12,
    13-26 and 27-39 as Coefficients_0_12, _13_26 and _27_39 make them, 40-159 with this frame's ratios as they are; then
    de-emphasis, doubling and 13 bits a sample."""
    now, last = state.LARpp[state.j], state.LARpp[state.j ^ 1]
    parts = ((0, 13, [(a >> 2) + (b >> 2) + (b >> 1) for a, b in zip(now, last)]),
             (13, 27, [(a >> 1) + (b >> 1) for a, b in zip(now, last)]),
             (27, 40, [(b >> 2) + (a >> 2) + (a >> 1) for a, b in zip(now, last)]),
             (40, 160, now))
    v0, v1, v2, v3, v4, v5, v6, v7 = state.v
    msr, sr = state.msr, []
    for start, end, LARp in parts:
        r0, r1, r2, r3, r4, r5, r6, r7 = map(gsm_larp_to_rp, LARp)
        for sri in wt[start:end]:  # the eight stages written out, as the game's routine has them
            sri -= (r7 * v7 + 0x4000) >> 15
            sri -= (r6 * v6 + 0x4000) >> 15
            v7 = v6 + ((r6 * sri + 0x4000) >> 15)
            sri -= (r5 * v5 + 0x4000) >> 15
            v6 = v5 + ((r5 * sri + 0x4000) >> 15)
            sri -= (r4 * v4 + 0x4000) >> 15
            v5 = v4 + ((r4 * sri + 0x4000) >> 15)
            sri -= (r3 * v3 + 0x4000) >> 15
            v4 = v3 + ((r3 * sri + 0x4000) >> 15)
            sri -= (r2 * v2 + 0x4000) >> 15
            v3 = v2 + ((r2 * sri + 0x4000) >> 15)
            sri -= (r1 * v1 + 0x4000) >> 15
            v2 = v1 + ((r1 * sri + 0x4000) >> 15)
            sri -= (r0 * v0 + 0x4000) >> 15
            v1 = v0 + ((r0 * sri + 0x4000) >> 15)
            v0 = sri
            msr = sri + ((28180 * msr + 0x4000) >> 15)
            sr.append(max(-0x8000, min(msr << 1, 0x7FFF)) & ~7)
    state.v = [v0, v1, v2, v3, v4, v5, v6, v7]
    state.msr = _s16(msr)  # a halfword in the slot
    return sr


class GsmBits:
    """GSM_BITS: fields taken low bit first through the clip's big-endian words."""

    def __init__(self, clip, pos):
        n = (len(clip) + 3) // 4
        self.bytes = struct.pack(f"<{n}I", *struct.unpack(f">{n}I", clip + bytes(4 * n - len(clip))))
        self.pos = pos
        self.held = self.left = 0

    def take(self, n):
        if self.left < n:  # 32 bytes more
            at = self.pos >> 3
            self.held = int.from_bytes(self.bytes[at:at + 32], "little") >> (self.pos & 7)
            self.left = 256 - (self.pos & 7)
        field = self.held & ((1 << n) - 1)
        self.held >>= n
        self.left -= n
        self.pos += n
        return field


def gsm_decode_clip(clip):
    """A MORT clip's 16-bit samples: its frame count is the halfword at 4 and its frames start at bit 0x60, as
    snd_gsm_slot.c reads them; the frames as gsm_decode_ring_frame does. A run of frames opens with a bit: 1 and
    four more for so many silent ones, 0 and seven more for so many coded ones."""
    ring, state, out = GsmBits(clip, 0x60), GsmState(), []
    take = ring.take
    run_left = silence_left = 0
    for _ in range(struct.unpack_from(">H", clip, 4)[0]):
        if run_left == 0 and silence_left == 0:
            if take(1):
                silence_left = take(4) + 1
            else:
                run_left = take(7) + 1
        if silence_left:
            silence_left -= 1
            out += [0] * 160
            continue
        run_left -= 1
        LARc = [take(n) for n in GSM_LARC_BITS]
        state.LARpp[state.j] = [gsm_mult_r(((c + mic) << 10) - (b << 1), inva) << 1
                                for c, (b, mic, inva) in zip(LARc, GSM_LAR_STEPS)]
        for _ in range(4):
            Nc, bc, Mc, xmaxc = take(7), take(2), take(2), take(6)
            erp = gsm_rpe_decoding(xmaxc, Mc, [take(3) for _ in range(13)])
            gsm_long_term_synthesis(state, Nc, bc, erp)
        out += gsm_short_term_filter(state, state.drp)
        state.j ^= 1
    return out


def voice_wav(clip):
    """A MORT clip as a WAV at its header's rate, the clip's bytes in an 're2a' chunk."""
    return wav_with(gsm_decode_clip(clip), struct.unpack_from(">H", clip, 6)[0], clip)


def voices_to_folder(data, folder):
    """The voices as FOLDER/bank.json (the table's flags) and vNNNN.wav per stream; True when the
    files give the bytes back."""
    import json
    streams = gsm_streams(data)
    if not streams:
        return False
    os.makedirs(folder, exist_ok=True)
    doc = {"format": "RE2 voices: a word count, then per stream a word (flag << 24 | offset); a flag other than 0 is 16,000 Hz where "
                     "the game asks for no rate, else 8,000; pack writes the offsets from the streams (vNNNN.wav, their 're2a' "
                     "chunks, in order)",
           "flags": [w >> 24 for w, _ in streams]}
    with open(os.path.join(folder, "bank.json"), "w", newline="\n") as f:
        f.write(json.dumps(doc) + "\n")
    for k, w in enumerate(in_parallel(voice_wav, [s for _, s in streams])):
        with open(os.path.join(folder, f"v{k:04d}.wav"), "wb") as f:
            f.write(w)
    return folder_to_voices(folder) == data


def folder_to_voices(folder):
    import json
    with open(os.path.join(folder, "bank.json")) as f:
        flags = json.load(f)["flags"]
    streams = []
    for w in sorted(n for n in os.listdir(folder) if n.endswith(".wav")):
        with open(os.path.join(folder, w), "rb") as f:
            streams.append(wav_re2a(f.read()))
    if len(flags) != len(streams):
        raise ValueError(f"bank.json has {len(flags)} flags, the folder {len(streams)} WAVs")
    at, table = 4 + 4 * len(streams), []
    for fl, s in zip(flags, streams):
        table.append(fl << 24 | at)
        at += len(s)
    return struct.pack(f">I{len(streams)}I", len(streams), *table) + b"".join(streams)


def mask_to_json(data):
    """A PR2 file, pictures laid over a camera's background, as JSON text; None when it is not one. As room_unpack_pr2
    (room_pr2.cpp) reads it: the picture's width, height and record count; each record (Pr2PackedRecord: flag_no, the low
    bytes of x and y, depth with their high bits on top, width, height) with its pixels, a byte each when flag_no has
    PR2_PLAIN_PIXELS, else run lengths a row, 0x80 for a run passed over, and CD up to an even offset; 256 colours, there in
    every file, which the game reads only when a record has plain pixels. rest: the bytes after them."""
    import json
    if data[:4] != b"\x01\x40\x00\xe0" or len(data) < 6:
        return None
    width, height, count = struct.unpack_from(">3H", data)
    at, records = 6, []
    try:
        for _ in range(count):
            flag_no, x, y, depth, w, h = struct.unpack_from(">HBBHBB", data, at)
            at += 8
            rec = {"flag_no": flag_no, "x": x | (depth & 0xC000) >> 6, "y": y | (depth & 0x2000) >> 5,
                   "depth": depth & 0x1FFF, "width": w, "height": h}
            if flag_no & 0x8000:
                rec["plain_pixels"] = [data[at + w * r:at + w * (r + 1)].hex() for r in range(h)]
                at += w * h
            else:
                rec["runs"] = []
                for _ in range(h):
                    row = ""
                    while len(row) < w:
                        row += ".#"[data[at] < 0x80] * (data[at] & 0x7F)
                        at += 1
                    rec["runs"].append(row)
            at += at % 2
            records.append(rec)
        colours = struct.unpack_from(">256H", data, at)
    except (IndexError, struct.error):
        return None
    return json.dumps({"format": "RE2 PR2 (pictures laid over the background; in runs, # goes in the depth, . is passed over)",
                       "width": width, "height": height, "records": records,
                       "palette_rgba5551": [f"{c:04X}" for c in colours], "rest": data[at + 512:].hex()}, indent=1)


def json_to_mask(text):
    """The PR2 file from mask_to_json's JSON."""
    import json
    doc = json.loads(text)
    out = bytearray(struct.pack(">HHH", doc["width"], doc["height"], len(doc["records"])))
    for k, r in enumerate(doc["records"]):
        x, y, depth, w, h = (r[n] for n in ("x", "y", "depth", "width", "height"))
        rows = r["plain_pixels"] if "plain_pixels" in r else r["runs"]
        digits = 2 if "plain_pixels" in r else 1  # a pixel's in a row
        pixel = "[0-9A-Fa-f]" if digits == 2 else "[#.]"
        if len(rows) != h or any(not re.fullmatch(f"{pixel}{{{digits * w}}}", row) for row in rows):
            raise ValueError(f"record {k}: its rows are not {h} of {w} pixels, " + ("two hex digits" if digits == 2 else "# or .") + " each")
        if not (0 <= x < 0x400 and 0 <= y < 0x200 and 0 <= depth < 0x2000) or bool(r["flag_no"] & 0x8000) != (digits == 2):
            raise ValueError(f"record {k}: x goes to 1023, y to 511, depth to 8191, and flag_no's top bit goes with plain_pixels")
        out += struct.pack(">HBBHBB", r["flag_no"], x & 0xFF, y & 0xFF, depth | (x & 0x300) << 6 | (y & 0x100) << 5, w, h)
        if digits == 2:
            out += bytes.fromhex("".join(rows))
        else:
            for m in (m for row in rows for m in re.finditer(r"#+|\.+", row)):
                n = len(m.group())
                skip = 0x80 if m.group()[0] == "." else 0
                out += bytes([skip | 0x7F]) * (n // 0x7F) + (bytes([skip | n % 0x7F]) if n % 0x7F else b"")
        out += b"\xCD" * (len(out) % 2)
    return bytes(out + struct.pack(">256H", *(int(c, 16) for c in doc["palette_rgba5551"])) + bytes.fromhex(doc["rest"]))


# ModelHeader, PartMesh and SubMesh (game.h), their offsets not yet pointers
MODEL_HEADER, PART_MESH, SUB_MESH, MESH_VTX = ">hhI4I", ">4I", ">3I2h", 16


G_VTX, G_TRI1, G_TRI2, G_ENDDL = 0x01, 0x05, 0x06, 0xDF  # the only commands in a model's display lists


def mesh_items(data):
    """[(part, 0 for its items or 1 for its buf_items, number, vertices, num_vertices, dlist)] of a model file, walked as
    Mapping_tmd (sub.cpp) does; None when it is not one: a record, a vertex or a display list's end is outside the file, a
    command is not one of the four, or two items share vertices."""
    if data[:2] != b"\x01\x41":
        return None
    items = []
    try:
        _, _, num_parts, parts, *_ = struct.unpack_from(MODEL_HEADER, data)
        for part in range(num_parts):
            num_items, *lists, _ = struct.unpack_from(PART_MESH, data, parts + 16 * part)
            for which, first in enumerate(lists):
                for n in range(num_items if first else 0):  # buf_items may be NULL
                    vertices, dlist, _, _, num_vertices = struct.unpack_from(SUB_MESH, data, first + 16 * n)
                    at = dlist
                    while data[at] in (G_VTX, G_TRI1, G_TRI2):
                        at += 8
                    if data[at] != G_ENDDL or vertices + MESH_VTX * num_vertices > len(data):
                        return None
                    items.append((part, which, n, vertices, num_vertices, dlist))
    except (IndexError, struct.error):
        return None
    claimed = sorted((v, v + MESH_VTX * n) for _, _, _, v, n, _ in items)
    return None if any(end > start for (_, end), (start, _) in zip(claimed, claimed[1:])) else items


def mesh_triangles(data, dlist):
    """The triangles of an item's display list, as numbers of its vertices. A vertex address counts from the item's own
    vertices: the game points segment 2 there (gSPSegment, draw_queue.cpp). The fields are gbi.h's, for F3DEX2."""
    loaded, triangles, at = {}, [], dlist
    while data[at] != G_ENDDL:
        w0, w1 = struct.unpack_from(">II", data, at)
        if data[at] == G_VTX:  # gsSPVertex: n, and v0 + n
            n, end = w0 >> 12 & 0xFF, w0 >> 1 & 0x7F
            for k in range(n):
                loaded[end - n + k] = (w1 & 0xFFFFFF) // MESH_VTX + k
        else:  # __gsSP1Triangle_w1: twice a vertex's place in each of three bytes
            for word in (w0, w1)[:1 if data[at] == G_TRI1 else 2]:
                triangles.append([loaded[b // 2] for b in word.to_bytes(4, "big")[1:]])
        at += 8
    return triangles


# A step of 0x4000 in a vertex's s is 256 texels (gSPTexture's scale of a half, 32 steps a texel). Each texture is loaded with a
# shift of 8 - its mask (draw_queue.cpp), so it is 2^mask texels: the texture's width, where that is a power of two, which it is
# in all but files 6083, 6162 and 6446. The same goes for t. om.cpp turns a scrolled texture back by it.
TEXTURE_TURN = 0x4000


def mesh_to_gltf(data):
    """A model file as glTF 2.0 text (one buffer, base64): a mesh per part, a primitive per item that has vertices: POSITION,
    TEXCOORD_0 (s and t over TEXTURE_TURN), COLOR_0 (the colour or normal bytes), _FLAG (MeshVtx.flag), and its display
    list's triangles. The bytes outside the vertices (header, tables, materials, display lists) go in a buffer view named in
    extras.re2mesh; pack writes each item's vertices back from the accessors."""
    import base64
    import json
    buf, views, accs, meshes, kept = bytearray(), [], [], {}, []

    def view(b, target=None):
        while len(buf) % 4:
            buf.append(0)
        views.append({"buffer": 0, "byteOffset": len(buf), "byteLength": len(b)} |
                     ({"target": target} if target else {}))
        buf.extend(b)
        return len(views) - 1

    def acc(b, ctype, n, typ, target=None, **kw):
        accs.append({"bufferView": view(b, target), "componentType": ctype, "count": n, "type": typ} | kw)
        return len(accs) - 1

    rest, at = bytearray(), 0
    for p, which, s, vo, vc, dl in sorted(mesh_items(data), key=lambda b: b[3]):
        if vc == 0:
            continue
        rest += data[at:vo]
        at = vo + MESH_VTX * vc
        vs = [struct.unpack_from(">hhhhhhBBBB", data, vo + MESH_VTX * k) for k in range(vc)]
        pos = [v[0:3] for v in vs]
        a = {"POSITION": acc(struct.pack(f"<{3 * vc}f", *[c for v in pos for c in v]), 5126, vc, "VEC3",
                             34962, min=[min(v[i] for v in pos) for i in range(3)],
                             max=[max(v[i] for v in pos) for i in range(3)]),
             "TEXCOORD_0": acc(struct.pack(f"<{2 * vc}f", *[c / TEXTURE_TURN for v in vs for c in v[4:6]]),
                               5126, vc, "VEC2", 34962),
             "COLOR_0": acc(bytes(c for v in vs for c in v[6:10]), 5121, vc, "VEC4", 34962, normalized=True),
             "_FLAG": acc(struct.pack(f"<{vc}f", *[v[3] for v in vs]), 5126, vc, "SCALAR", 34962)}
        tris = mesh_triangles(data, dl)
        prim = {"attributes": a, "mode": 4 if tris else 0}
        if tris:
            prim["indices"] = acc(struct.pack(f"<{3 * len(tris)}H", *[i for t in tris for i in t]),
                                  5123, 3 * len(tris), "SCALAR", 34963)
        m = meshes.setdefault(p, {"name": f"part {p}", "primitives": []})
        prim["extras"] = {"list": "buf_items" if which else "items", "item": s}
        m["primitives"].append(prim)
        kept.append([vo, vc, p, len(m["primitives"]) - 1])
    rest += data[at:]
    rv = view(bytes(rest))
    order = sorted(meshes)
    for blk in kept:
        blk[2] = order.index(blk[2])
    doc = {"asset": {"version": "2.0", "generator": "re2_rom.py"},
           "scene": 0, "scenes": [{"nodes": list(range(len(order)))}],
           "nodes": [{"name": f"part {p}", "mesh": k} for k, p in enumerate(order)],
           "meshes": [meshes[p] for p in order], "accessors": accs, "bufferViews": views,
           "buffers": [{"byteLength": len(buf),
                        "uri": "data:application/octet-stream;base64," + base64.b64encode(bytes(buf)).decode()}],
           "extras": {"re2mesh": {"rest": rv, "vertices": kept,
                                  "note": "rest: the file's bytes outside its vertices (header, the tables of parts and "
                                          "items, materials, F3DEX2 display lists); vertices: "
                                          "[file offset, how many, mesh, primitive]"}}}
    return json.dumps(doc, indent=1)


def gltf_to_mesh(text):
    """The cart's mesh bytes from mesh_to_gltf's glTF. The display lists are kept as they are, so each primitive needs as many vertices
    as it had, in the types mesh_to_gltf writes."""
    import base64
    import json
    doc = json.loads(text)
    buf = base64.b64decode(doc["buffers"][0]["uri"].split(",", 1)[1])

    def read(attrs, name, ctype, typ, count):
        a = doc["accessors"][attrs[name]]
        if (a["componentType"], a["type"], a["count"]) != (ctype, typ, count):
            raise ValueError(f"{where}: {name} is {a['count']} {a['type']} of type {a['componentType']}; it has to be {count} {typ} "
                             f"of type {ctype}")
        v = doc["bufferViews"][a["bufferView"]]
        form = "<" + {"SCALAR": "1", "VEC2": "2", "VEC3": "3", "VEC4": "4"}[typ] + {5126: "f", 5121: "B"}[ctype]
        at, step = v.get("byteOffset", 0) + a.get("byteOffset", 0), v.get("byteStride") or struct.calcsize(form)
        return [c for k in range(count) for c in struct.unpack_from(form, buf, at + step * k)]

    ex = doc["extras"]["re2mesh"]
    rv = doc["bufferViews"][ex["rest"]]
    rest = buf[rv["byteOffset"]:rv["byteOffset"] + rv["byteLength"]]
    out, at = bytearray(), 0
    for vo, vc, mi, pi in ex["vertices"]:
        attrs, where = doc["meshes"][mi]["primitives"][pi]["attributes"], f"mesh {mi}, primitive {pi}"
        pos, uv = read(attrs, "POSITION", 5126, "VEC3", vc), read(attrs, "TEXCOORD_0", 5126, "VEC2", vc)
        col, flag = read(attrs, "COLOR_0", 5121, "VEC4", vc), read(attrs, "_FLAG", 5126, "SCALAR", vc)
        take = vo - len(out)
        out += rest[at:at + take]
        at += take
        for k in range(vc):
            out += struct.pack(">hhhhhh", *[round(c) for c in pos[3 * k:3 * k + 3]], round(flag[k]),
                               *[round(c * TEXTURE_TURN) for c in uv[2 * k:2 * k + 2]]) + bytes(col[4 * k:4 * k + 4])
    return bytes(out + rest[at:])


ENEMY_FILES = 0x80126C20  # gEnemyFiles: from a character's place in it, the ids of its eight files
# gEnemyFileIndex_Leon, _Claire, _PlayerE and _PlayerCD, and how many records each has: four halfwords, the last a
# character's place in gEnemyFiles, FFFF for none
ENEMY_FILE_INDEX = ((0x80128750, 76), (0x801289B0, 76), (0x80128C10, 76), (0x80128E70, 46))
# The player's files: gPlSeqFiles and gPlKanFiles, a halfword for each of 16 kinds of player (Player_set), and for the weapon
# held gPlWeaponSeqFiles and gPlWeaponKanFiles, 16 pointers, each to 19 words (Pl_weapon_ch)
PL_SEQ_FILES, PL_KAN_FILES = 0x8010DB20, 0x8010DB40
PL_WEAPON_SEQ_FILES, PL_WEAPON_KAN_FILES = 0x80110CF0, 0x80110D30
def anim_pairs(rom):
    """[(sequence file, composite file)] the game's loaders name together: Emd_load (em_set.cpp) gives files 1, 3 and 5 of a
    character's eight in gEnemyFiles to asset_load_bitpacked and 2, 4 and 6 to asset_load_composite; Player_set and
    Pl_weapon_ch read the tables above."""
    o1, load = overlay_data(rom, 1)
    H = lambda a: struct.unpack_from(">H", o1, a - load)[0]
    W = lambda a: struct.unpack_from(">I", o1, a - load)[0]
    pairs = []
    for index, records in ENEMY_FILE_INDEX:
        for k in range(records):
            base = H(index + 8 * k + 6)
            if base != 0xFFFF:
                pairs += [(H(ENEMY_FILES + 2 * (base + n)), H(ENEMY_FILES + 2 * (base + n + 1))) for n in (1, 3, 5)]
    for kind in range(16):
        pairs.append((H(PL_SEQ_FILES + 2 * kind), H(PL_KAN_FILES + 2 * kind)))
        seq, kan = W(PL_WEAPON_SEQ_FILES + 4 * kind), W(PL_WEAPON_KAN_FILES + 4 * kind)
        pairs += [(W(seq + 4 * n), W(kan + 4 * n)) for n in range(19)]
    return [p for p in pairs if not {0xFFFF, 0xFFFFFFFF} & {*p}]


def halfword_stream(data):
    """The file as bitstream_open and bits_get (asset_load.cpp) take it: one number, its halfwords in order, low bit first."""
    even = data[:len(data) & ~1]
    return int.from_bytes(struct.pack(f"<{len(even) // 2}H", *struct.unpack(f">{len(even) // 2}H", even)), "little")


def clip_decode(data):
    """(words, how many of them are the table) of a file asset_decode_bitpacked (asset_load.cpp) unpacks, or None when it is
    not one. Its three parts: the table, a count and that many words in a 9-bit and a 15-bit half; the words' low 12 bits,
    a first value and then runs of a step, counted in halves; the words' upper bits, for runs of words."""
    stream, size, at = halfword_stream(data), 8 * len(data), 0

    def bits(n):
        nonlocal at
        value = stream >> at & (1 << n) - 1
        at += n
        return value

    def code(longest):  # how many zeros stand before a 1, which goes too; None for longest zeros
        nonlocal at
        for zeros in range(longest):
            if stream >> at + zeros & 1:
                at += zeros + 1
                return zeros
        return None

    table = bits(8)
    words = [bits(9) | bits(15) << 16 for _ in range(table)]
    value = bits(12)
    words.append(value)
    halves = 2 * value
    while at < size:
        zeros = code(5)
        if zeros is None:
            break
        run = zeros + 1 if zeros < 3 else bits(8 if zeros == 3 else 11)
        zeros = code(6)
        if zeros is None:
            at += 7
            step = bits(12) - 0x1000
        else:
            step = 2 - zeros if zeros < 3 else bits(4) if zeros == 3 else bits(9) if zeros == 4 else ~bits(2)
        halves &= ~1
        for _ in range(run):
            halves += step
            words.append(halves >> 1 & 0x7FFFFFFF)
    at += 16
    upper, word, index = {}, table, 0
    while at < size:
        zeros = code(2)
        if zeros is None:
            return (merged, table) if (merged := with_upper(words, upper)) else None
        run = bits(8) if zeros else 1
        zeros = code(3)
        if zeros is not None:  # else the last index counts again; no file has that
            index = bits(4) if zeros == 0 else bits(6) + 0x10 if zeros == 1 else bits(10) + 0x50
        word += index
        fields = bits(3)
        value = (bits(4) << 12 if fields & 1 else 0) | (bits(8) << 16 if fields & 2 else 0) | (bits(8) << 24 if fields & 4 else 0)
        for k in range(run):
            upper[word + k] = upper.get(word + k, 0) | value
        word += run - 1
    return None


def with_upper(words, upper):
    """words with their upper bits put in; None when some are for a word that is not there."""
    if upper and max(upper) >= len(words):
        return None
    return [w | upper.get(k, 0) for k, w in enumerate(words)]


def clip_table(words, n):
    """[(byte offset, frame count)] of a sequence file's table (Joint_move reads offset << 16 | count), or None unless the
    sequences lie one after another from the table's end to within the words, unused entries last."""
    t = [(w >> 16, w & 0xFFFF) for w in words[:n]]
    used = [e for e in t if e[1]]
    at = 4 * n
    for offset, count in used:
        if offset != at:
            return None
        at += 4 * count
    if not used or any(count for _, count in t[len(used):]) or at > 4 * len(words):
        return None
    return t


def clip_encode(words, n):
    """(the stream as one number, how many bits) of a sequence file's words, n of them its table: clip_decode the other way. Where
    more than one coding would do, the one the cartridge has. None when a step is too long for any code."""
    stream = size = 0

    def put(value, bits):
        nonlocal stream, size
        stream |= (value & (1 << bits) - 1) << size
        size += bits

    put(n, 8)
    for x in words[:n]:
        put(x & 0x1FF, 9)
        put(x >> 16, 15)
    vals = [x & 0xFFF for x in words[n:]]
    put(vals[0], 12)
    i, v = 1, vals[0]
    while i < len(vals):
        run, step = 0, 0
        for d in (2 * (vals[i] - v), 2 * (vals[i] - v) + 1):  # of two equal runs, the one of the even step
            k = 0
            while i + k < len(vals) and k < 2047 and (2 * v + (k + 1) * d) >> 1 == vals[i + k]:
                k += 1
            if k > run:
                run, step = k, d
        if run == 0 or not -0x1000 <= step < 0x200:
            return None
        if run <= 3:
            put(1 << run - 1, run)
        elif run < 256:
            put(8 | run << 4, 12)
        else:
            put(16 | run << 5, 16)
        if 0 <= step <= 2:
            put(1 << 2 - step, 3 - step)
        elif 0 <= step < 16:
            put(8 | step << 4, 8)
        elif 0 <= step:
            put(16 | step << 5, 14)
        elif step >= -4:
            put(32 | (~step & 3) << 6, 8)
        else:
            put(64 | (step & 0xFFF) << 7, 19)
        i += run
        v = vals[i - 1]
    put(0, 16)  # the steps end, the upper bits follow
    upper = [(j, x & 0xFFFFF000) for j, x in enumerate(words) if j >= n and x & 0xFFFFF000]
    word, j = n, 0
    while j < len(upper):
        first, value = upper[j]
        run = 1
        while j + run < len(upper) and upper[j + run] == (first + run, value) and run < 255:
            run += 1
        while first - word > 0x44F:  # too far for one index: a run of one word with nothing in it on the way
            put(1, 1)
            put(4 | 0x3FF << 3, 13)
            put(0, 3)
            word += 0x44F
        put(1, 1) if run == 1 else put(2 | run << 2, 10)
        index = first - word
        if index < 0x10:
            put(1 | index << 1, 5)
        elif index < 0x50:
            put(2 | index - 0x10 << 2, 8)
        else:
            put(4 | index - 0x50 << 3, 13)
        put((1 if value & 0xF000 else 0) | (2 if value & 0xFF0000 else 0) | (4 if value & 0xFF000000 else 0), 3)
        for shift, bits in ((12, 4), (16, 8), (24, 8)):
            if value >> shift & (1 << bits) - 1:
                put(value >> shift, bits)
        word, j = first + run - 1, j + run
    put(0, 16)  # the end
    return stream, size


def json_rows(doc, keys):
    """doc as indented JSON with each item of the lists named in keys on one line."""
    import json
    parts = []
    for k, v in doc.items():
        if k in keys and v:
            rows = ",\n  ".join(json.dumps(x, ensure_ascii=False) for x in v)
            parts.append(f" {json.dumps(k)}: [\n  {rows}\n ]")
        else:
            parts.append(f" {json.dumps(k)}: " + json.dumps(v, indent=1).replace("\n", "\n "))
    return "{\n" + ",\n".join(parts) + "\n}"


def clip_to_json(data, composites):
    """A sequence file as JSON: each table entry's frames (a frame's number, and flag bits 12-31 where set),
    any word no sequence holds, and the cart's bits after the end code; or, when clip_encode
    does not give the cart's bits back, the encoded bytes in base64."""
    import base64
    words, n = clip_decode(data)
    claimed, clips = set(range(n)), []
    for o, c in clip_table(words, n):
        fr = words[o // 4:o // 4 + c] if c else []
        claimed |= set(range(o // 4, o // 4 + c))
        clip = {"frames": [f & 0xFFF for f in fr]} if c else {"frames": [], "offset": o}
        flags = {str(k): f"{f >> 12:05X}" for k, f in enumerate(fr) if f >> 12}
        if flags:
            clip["flags"] = flags
        clips.append(clip)
    doc = {"format": "RE2 sequences (asset_decode_bitpacked): which frame of the movement data to show, one after another",
           "composites": sorted(composites),
           "note": "frames: numbers of the frames in the data the composites put together; flags: a frame's place in that list, "
                   "0 for the first -> the word's bits 12-31 (hex). pack encodes the frames again (re2_rom.py "
                   "clip_encode); after_end: the cart's bits after the end code, never read",
           "unclaimed": [[k, f"{w:08X}"] for k, w in enumerate(words) if k not in claimed]}
    enc = clip_encode(words, n)
    cart = int.from_bytes(b"".join(data[k:k + 2][::-1] for k in range(0, len(data) & ~1, 2)), "little")
    if enc and len(data) % 2 == 0 and 8 * len(data) >= enc[1] and cart & ((1 << enc[1]) - 1) == enc[0]:
        doc["after_end"] = {"bits": 8 * len(data) - enc[1], "value": f"{cart >> enc[1]:X}"}
    else:
        doc["encoded"] = base64.b64encode(data).decode()
    doc["clips"] = clips
    return json_rows(doc, ("clips",))


def json_to_clip(text):
    """The cart's bytes from clip_to_json's JSON: the table made from the frame counts
    (an empty entry keeps its offset), the frames, encoded, then after_end."""
    import base64
    import json
    doc = json.loads(text)
    if "encoded" in doc:
        return base64.b64decode(doc["encoded"])
    clips = doc["clips"]
    if len(clips) > 255:
        raise ValueError(f"{len(clips)} sequences; the table holds 255")
    words, at = [], 4 * len(clips)
    for k, c in enumerate(clips):
        cnt = len(c["frames"])
        if cnt > 255 or at >= 0x8000 or any(not 0 <= f < 0x1000 for f in c["frames"]):
            raise ValueError(f"sequence {k}: a sequence has 255 frames at most (anim.b[1] counts them), a frame's number is 0 to 4095, "
                             "and the last sequence starts below 0x8000")
        if any(f not in map(str, range(cnt)) or not 0 <= int(v, 16) < 1 << 20 for f, v in c.get("flags", {}).items()):
            raise ValueError(f"sequence {k}: a flag stands on a place in frames, 0 to {cnt - 1}, and has 5 hex digits at most")
        words.append((c.get("offset", at) if cnt == 0 else at) << 16 | cnt)
        at += 4 * cnt
    for c in clips:
        fl = c.get("flags", {})
        words += [f | int(fl.get(str(k), "0"), 16) << 12 for k, f in enumerate(c["frames"])]
    for k, w in doc["unclaimed"]:
        words.extend([0] * (k + 1 - len(words)))
        words[k] = int(w, 16)
    enc = clip_encode(words, len(clips))
    if enc is None:
        raise ValueError("a frame's number is 256 or more above the one before it, or more than 2048 below; the file has no code for that")
    v, bits = enc
    ae = doc["after_end"]
    v |= int(ae["value"], 16) << bits
    bits += ae["bits"]
    return b"".join(struct.pack(">H", v >> (16 * k) & 0xFFFF) for k in range((bits + 15) // 16))


def composite_read(d, get):
    """A composite file's (frames_off, links_off, frame_size, num_parts, [(file, times)], what asset_decode_composite makes of
    it, [(file, its offset there)]), or None. The file: the first two words of an AnimHdr (game.h) with their halfwords
    swapped, a count, then a halfword an entry: a file's number in 12 bits, 0 for zeros a frame long, and how often, less
    one, in 4. A frame is three words, then 36 bits a part (J_seq, joint.cpp)."""
    if len(d) < 10 or len(d) != 10 + 2 * struct.unpack_from(">H", d, 8)[0]:
        return None
    links_off, frames_off, num_parts, frame_size = struct.unpack_from(">4H", d)
    if not num_parts or frame_size != 12 + (36 * num_parts + 31) // 32 * 4 or frames_off < 8:
        return None
    whole, entries, places = bytearray(struct.pack(">4H", frames_off, links_off, frame_size, num_parts)), [], []
    for e in struct.unpack_from(f">{len(d) // 2 - 5}H", d, 10):
        number, times = e & 0xFFF, (e >> 12) + 1
        entries.append((number, times))
        part = get(number) if number else bytes(frame_size)
        if not part or len(part) % 4:
            return None
        if number:
            places.append((number, len(whole)))
        whole += part * times
    if len(whole) < frames_off or (len(whole) - frames_off) % frame_size:
        return None
    return frames_off, links_off, frame_size, num_parts, entries, bytes(whole), places


def composite_to_json(d, get):
    frames_off, links_off, frame_size, num_parts, entries, _, _ = composite_read(d, get)
    doc = {"format": "RE2 composite file (asset_decode_composite): an object's movement data, put together from other files",
           "frames_off": frames_off, "links_off": links_off, "frame_size": frame_size, "num_parts": num_parts,
           "note": "the data starts with these four halfwords (AnimHdr); then come the files, each as often as times says, or "
                   "zero_frames frames of zeros",
           "files": [{"file": n, "times": t} if n else {"zero_frames": t} for n, t in entries]}
    return json_rows(doc, ("files",))


def json_to_composite(text):
    import json
    doc = json.loads(text)
    out = struct.pack(">5H", doc["links_off"], doc["frames_off"], doc["num_parts"], doc["frame_size"], len(doc["files"]))
    for f in doc["files"]:
        number, times = (f["file"], f["times"]) if "file" in f else (0, f["zero_frames"])
        if not 1 <= times <= 16 or not (0 < number < 0x1000 or "file" not in f):
            raise ValueError(f"{f}: a file's number is 1 to 4095, and it comes 1 to 16 times")
        out += struct.pack(">H", times - 1 << 12 | number)
    return out


def movement_fields(doc, size):
    """The bytes the decoded fields of a .movement.json give, zeros elsewhere. An error when a value does not fit, or when two parts'
    links, or a link and what the residual says, want the same byte."""
    out = bytearray(size)
    frame_size, links = doc["frame_size"], doc.get("links_off", 0) & 0xFFFC
    if len(doc.get("parts", [])) not in (0, doc["num_parts"]):
        raise ValueError(f"there are {doc['num_parts']} parts")
    taken = {at + k: None for at, hx in doc.get("residual", ()) for k in range(len(hx) // 2)}
    taken |= {(links - 8 + k): None for k in range(4 * doc["num_parts"])}
    for p, part in enumerate(doc.get("parts", [])):  # the file starts 8 bytes into the data
        if len(part["position"]) != 3:
            raise ValueError(f"part {p}: a position is x, y, z")
        for a, v in enumerate(part["position"]):
            struct.pack_into(">h", out, ((3 * p + a) ^ 1) * 2, v)
        struct.pack_into(">I", out, links - 8 + 4 * p, part["link_offset"] << 16 | len(part["links"]))
        for c, linked in enumerate(part["links"]):
            at = ((links + part["link_offset"] + c) ^ 3) - 8
            if not 0 <= at < doc["frames_at"] or taken.setdefault(at, linked) != linked:
                raise ValueError(f"part {p}: its links lie where another part's do, or something else: there is no room for more")
            out[at] = linked
    for k, frame in enumerate(doc["frames"]):
        at = doc["frames_at"] + k * frame_size
        places = frame["root"], frame["null_pos"]
        if len(frame["angles"]) != doc["num_parts"] or any(len(v) != 3 for v in (*places, *frame["angles"])) or \
                any(not -0x8000 <= v < 0x8000 for v in places[0] + places[1]):
            raise ValueError(f"frame {k}: root and null_pos are x, y, z, -32768 to 32767, and {doc['num_parts']} parts have x, y, z angles")
        for h, v in zip((1, 0, 3, 2, 5, 4), places[0] + places[1]):
            struct.pack_into(">h", out, at + 2 * h, v)
        packed = 0
        for j, (x, y, z) in enumerate(frame["angles"]):
            packed |= ((x & 0xFFF) | (y & 0xFFF) << 12 | (z & 0xFFF) << 24) << (36 * j)
        for w in range((frame_size - 12) // 4):
            struct.pack_into(">I", out, at + 12 + 4 * w, packed >> (32 * w) & 0xFFFFFFFF)
    return bytes(out)


def movement_to_json(data, composite, off, frames_off, links_off, frame_size, num_parts):
    """A file of movement data (at offset OFF of what COMPOSITE puts together) as JSON, or None. The first one holds the parts'
    places and links too, as PartsWork_link (joint.cpp) reads them."""
    doc = {"format": "RE2 movement data (AnimHdr's frames, and in a first file the parts)", "composite": composite, "offset": off,
           "frame_size": frame_size, "num_parts": num_parts,
           "note": "root: the first part's place x, y, z; null_pos: the object's own place, x, y, z, which Null_pos_set adds and "
                   "Spd_get takes its speed from; angles: x, y, z a part, 0x1000 a turn. parts: each part's place before any movement, "
                   "and the parts linked to it. "
                   "residual: [offset, hex] XORed over the fields' bytes (the bytes no field holds)"}
    if off < frames_off:
        if off != 8 or (len(data) + 8 - frames_off) % frame_size:
            return None
        links, parts = links_off & 0xFFFC, []
        for p in range(num_parts):
            at = links - 8 + 4 * p
            if at < 0 or at + 4 > len(data):
                return None
            first, count = struct.unpack_from(">HH", data, at)
            where = [((links + first + c) ^ 3) - 8 for c in range(count)]
            if count > num_parts or any(not 0 <= w < len(data) for w in where):
                return None
            parts.append({"position": [struct.unpack_from(">h", data, ((3 * p + a) ^ 1) * 2)[0] for a in range(3)],
                          "links": [data[w] for w in where], "link_offset": first})
        doc["links_off"] = links_off
        doc["parts"] = parts
        doc["first_frame"], doc["frames_at"] = 0, frames_off - 8
    else:
        if (off - frames_off) % frame_size or len(data) % frame_size:
            return None
        doc["first_frame"], doc["frames_at"] = (off - frames_off) // frame_size, 0
    frames = []
    for at in range(doc["frames_at"], len(data), frame_size):
        root = [struct.unpack_from(">h", data, at + 2 * h)[0] for h in (1, 0, 3, 2, 5, 4)]
        packed = sum(struct.unpack_from(">I", data, at + 12 + 4 * w)[0] << (32 * w) for w in range((frame_size - 12) // 4))
        frames.append({"root": root[:3], "null_pos": root[3:],
                       "angles": [[packed >> (36 * j + 12 * a) & 0xFFF for a in range(3)] for j in range(num_parts)]})
    doc["frames"] = frames
    try:
        fields = movement_fields(doc, len(data))
    except (ValueError, struct.error):
        return None
    res = bytes(a ^ b for a, b in zip(data, fields))
    doc["residual"] = [[m.start(), m.group(0).hex()] for m in re.finditer(rb"[^\0]+", res)]
    return json_rows(doc, ("parts", "frames", "residual"))


def json_to_movement(text):
    import json
    doc = json.loads(text)
    end = doc["frames_at"] + len(doc["frames"]) * doc["frame_size"]
    out = bytearray(movement_fields(doc, end))
    for at, hx in doc["residual"]:
        for k, v in enumerate(bytes.fromhex(hx)):
            out[at + k] ^= v
    return bytes(out)


def anim_assets(rom, get):
    """({sequence file: {composite files}}, {composite file: ...}, {movement file: (composite, offset, frames_off, links_off,
    frame_size, num_parts)}) for every pair the loaders name that decodes: the composite's files are there, the sequences lie
    in order, and they name only frames the composite has."""
    clips, wholes, files = {}, {}, {}
    lists = [anim_list(get(i)) for i in sorted(room_anim_ids(rom)) if get(i)]
    for cl, ix in anim_pairs(rom) + [(c, i) for es in lists if es for i, c, _ in es]:
        d = get(ix)
        whole = composite_read(d, get) if d else None
        if whole is None:
            continue
        frames_off, links_off, frame_size, num_parts, _, data, places = whole
        frames = (len(data) - frames_off) // frame_size
        c = get(cl)
        dec = clip_decode(c) if c else None
        t = clip_table(*dec) if dec else None
        if t is None or any((f & 0xFFF) >= frames for o, n in t for f in dec[0][o // 4:o // 4 + n]):
            continue
        clips.setdefault(cl, set()).add(ix)
        wholes[ix] = whole
        for a, off in places:
            files.setdefault(a, (ix, off, frames_off, links_off, frame_size, num_parts))
    return clips, wholes, files


# An instruction's length is what its handler (the table Sce_jmp_tbl) adds to the pc; the handlers that jump instead
# (Evt_end, Evt_chain, Else_ck, Ewhile, Goto, Return, Break) take the PlayStation version's size (OpenBiohazard2,
# fileio/rdt_scd.go).
# op: its handler in Sce_jmp_tbl (sce0.cpp), then its operands in order, each the name of what the handler does with it
# (sce1.cpp, sce2.cpp, door.cpp). b a byte, c a signed one, h a signed halfword, H an unsigned one, a number before them a
# list, _ a byte that the handler never reads; and five byte kinds written as words: F a bank of Flg_addr, ? a comparison (Cmp),
# = a sum (Calc_branch), S a speed (Speed_set), M a member of the object (Load_member_branch). AT is an SCE_AOT over a rect, AT4
# over four corners; a DOOR is an IN_DOOR_WORK. Sce_bgm_control's pan is handed on, but Snd_bgm_ctr never looks at it.
SCRIPT_AT = "No:b Id:b Type:b nFloor:b Super:b X:h Z:h W:H D:H "
SCRIPT_AT4 = "No:b Id:b Type:b nFloor:b Super:b corners:8h "
SCRIPT_DOOR = ("Next_pos:3h Next_cdir_y:h Next_stage:b Next_room:b Next_cut:b Next_nfloor:b Dtex_type:b Door_type:b "
               "Knock_type:b Key_id:b Key_type:b _")
SCRIPT_ITEM = "get_id:H count:H taken_flag:H model_no:b flags:b"
SCRIPT_OPS = """
00 Nop
01 Evt_end
02 Evt_next
03 Evt_chain _ _ Evt_no:b
04 Evt_exec Task_level:b _ Evt_no:b
05 Evt_kill Task_level:b
06 Ifel_ck _ offset:H
07 Else_ck _ offset:H
08 Endif _
09 Sleep
0A Sleeping Lcnt:H
0B Wsleep
0C Wsleeping
0D For _ offset:h Lcnt:h
0E Next _
0F While Ofs:b offset:h
10 Ewhile _
11 Do _ offset:h
12 Edwhile Ofs:b
13 Switch var:b offset:H
14 Case _ offset:H value:h
15 Default _
16 Eswitch _
17 Goto Ifel_ctr:b Loop_ctr:b _ offset:h
18 Gosub Evt_no:b
19 Return _
1A Break _
1B For2 _ offset:h _ var:b
1C Break_point
1D Work_copy var:b offset:b wide:b
1E Nop
1F Nop
20 Nop
21 Ck flags:F bit:b on:b
22 Set flags:F bit:b on:b
23 Cmp _ var:b is:? value:h
24 Save var:b value:h
25 Copy var:b from:b
26 Calc _ sum:= var:b value:h
27 Calc2 sum:= var:b from:b
28 Sce_rnd
29 Cut_chg Cut_no:b
2A Cut_old
2B Message_on _ Mess_no:b Attr:b Stop_flg:H
2C Aot_set AT Data:3H
2D Obj_model_set No:b Id:b anim_mode:b frames_per_cel:b cel_count:b nFloor:b Super:b Type:H Be_flg:H Attribute:h pos:3h Cdir:3h Ofs:3h At_whd:3h
2E Work_set Work_kind:b Work_no:c
2F Speed_set speed:S value:h
30 Add_speed
31 Add_aspeed
32 Pos_set _ pos:3h
33 Dir_set _ Cdir:3h
34 Member_set Member:M value:h
35 Member_set2 Member:M var:b
36 Se_on EDTNo:b SENo:b flg_3D:b Work_kind:b Work_no:b pos:3h
37 Sca_id_set No:b Id:H
38 Flr_set No:b on:b
39 Dir_ck _ pos:3h
3A Sce_espr_on _ Id:b Tp:b Work_kind:b Work_no:c Mag:H pos:3h dir_y:h
3B Door_aot_set AT DOOR
3C Cut_auto on:b
3D Member_copy var:b Member:M
3E Member_cmp _ Member:M is:? value:h
3F Plc_motion Routine_1:b Move_no:b Sce_flg:b
40 Plc_dest _ Routine_1:b Set_flg_no:b Dest_x:h Dest_z:h
41 Plc_neck kind:b point:3h Sce_add_dir_y:b Sce_add_dir_z:b
42 Plc_ret
43 Plc_flg how:b Sce_flg:H
44 Sce_em_set _ slot:c id:b type:H floor:b sound_type:b model_type:b set_flag:b pos:3h dir_y:h timer0:h timer1:h
45 Col_chg_set mode:b frame:b frames_per_cel:b cel_count:b
46 Aot_reset No:c Id:b Type:b Data:3H
47 Aot_on No:b
48 Super_set _ Super:b Parts_no:b pos:3h Cdir:3h
49 Super_reset _ Cdir:3h
4A Plc_gun Routine_1:b
4B Cut_replace cut_a:b cut_b:b
4C Sce_espr_kill Id:b Tp:b Work_kind:b Work_no:c
4D Door_model_set id:b kind:b type:b be_flags:b part_no:b flags:H attribute:h pos:3h Cdir:3h
4E Item_aot_set AT ITEM
4F Sce_key_ck on:b Key:H
50 Sce_trg_ck on:b Key:H
51 Sce_bgm_control id:b play:b num:b vol:b pan:b
52 Sce_espr_control Id:b Tp:b rtn:b Work_kind:b Work_no:c
53 Sce_fade_set No:b kind:b colors:b Add:h
54 Sce_espr3d_on _ Id:b Tp:b Work_kind:b Work_no:c Mag:H pos:3h pos2:3h dir_y:h
55 Member_calc _ sum:= Member:M value:h
56 Member_calc2 sum:= Member:M var:b
57 Sce_bgmtbl_set _ stage:b room:b bgm:2H
58 Plc_rot which:b value:h
59 Xa_on mode:b no:H
5A sce_op_weapon_chg Id:b
5B Plc_cnt Move_cnt:b
5C Sce_shake_on x:c y:c
5D Mizu_div_set _
5E Keep_Item_ck Id:b
5F Xa_vol volume:b
60 Kage_set Work_kind:b Work_no:c rgb:3b Half_x:H Half_z:H Off_x:h Off_z:h
61 Cut_be_set Cut_no:b n:b Be_flg:b
62 Sce_Item_lost Id:b
63 Plc_gun_eff
64 Sce_espr_on2 No:b Id:b Tp:b Work_kind:b Work_no:c Mag:H pos:3h dir_y:h
65 Sce_espr_kill2 No:b
66 Plc_stop
67 Aot_set_4p AT4 Data:3H
68 Door_aot_set_4p AT4 DOOR
69 Item_aot_set_4p AT4 ITEM
6A Light_pos_set _ light:b axis:b value:h
6B Light_kido_set light:b L:H
6C Rbj_reset
6D Sce_scr_move _ Scrl_y:h
6E Parts_set _ Parts_no:c kind:c value:H
6F Movie_on no:b
70 Splc_ret
71 Splc_sce
72 Super_on _ Super:b Parts_no:b pos:3h Cdir:3h
73 Mirror_set Mirror_flg:b Mirror_pos:h Mirror_min:h Mirror_max:h
74 Sce_fade_adjust No:b Kido:h
75 Sce_espr3d_on2 No:b Id:b Tp:b Work_kind:b Work_no:c Mag:H pos:3h pos2:3h dir_y:h
76 Sce_Item_get Id:b Num:b
77 Sce_line_start _ _ _
78 Sce_line_main _ _ _ _ _
79 Sce_line_end
7A Sce_parts_bomb _ Parts_no:b rgb:3b V0_x:h V0_z:h Gxz:h V0_y:h G:h
7B Sce_parts_down Parts_no:b Old_x:h Old_z:h Old_y:h _ Timer1:b Old2:3h
7C Light_color_set light:b rgb:3b _
7D Light_pos_set2 Cut_no:b light:b axis:b value:h
7E Light_kido_set2 _ Cut_no:b light:b L:H
7F Light_color_set2 Cut_no:b light:b rgb:3b
80 Se_vol percent:b
81 sce_op_item_cmp is:? Num:b
82 sce_op_espr_task Work_kind:b Work_no:c
83 sce_op_plc_heal
84 sce_op_st_map_hint map_hint:b
85 sce_op_em_pos_ck enemy_a:b enemy_b:b Flg:b Att:H
86 sce_op_poison_ck
87 sce_op_poison_clr
88 sce_op_item_lost2 Id:b Num:b
89 sce_op_partner_life_reset
8A sce_op_rumble_set0 _ frames:H delay:H
8B sce_op_rumble_set1 level:b frames:H delay:H
8C sce_op_rumble_fade _ start_level:b end_level:b frames:H delay:H
"""
SCRIPT_WORDS = {
    "F": ["System_flg", "Status_flg", "Stop_flg", "Scenario_flg", "Common_flg", "Room_flg", "Enemy_flg", "Enemy_flg2",
          "Item_flg", "Map_flg", "Use_flg", "Mess_flg", "Room_enemy_flg", *(f"Pri_be_flg[{k}]" for k in range(16)),
          "Zapping_flg", "Rbj_set_flg", "Key_flg", "Map_c_flg", "Map_i_flg", "Item_flg2", "Map_o_flg"],
    "?": ["==", ">", ">=", "<", "<=", "!=", "&"],
    "=": ["+", "-", "*", "/", "%", "|", "&", "^", "~", "<<", ">>", ">> signed"],
    "S": ["Spd_x", "Spd_y", "Spd_z", "Dspd_x", "Dspd_y", "Dspd_z", "Aspd_x", "Aspd_y", "Aspd_z", "Adspd_x", "Adspd_y",
          "Adspd_z"],
    "M": ["Be_flg low", "Be_flg high", "Routine_0", "Routine_1", "Routine_2", "Routine_3", "Id", "Type", "At_obj_no",
          "At_sce_no", "Attribute", "M.t.x", "M.t.y", "M.t.z", "Cdir.x", "Cdir.y", "Cdir.z", "nFloor", "Status_flg",
          "Ground", "Dest_x", "Dest_z", "Sce_flg", "Sce_free0", "Sce_free1", "Sce_free2", "Sce_free3", "Spd.b[0]",
          "Spd.v.x", "Spd.v.y", "Spd.v.z", "anim.b[2]", "Atd[0].Ofs_x", "Atd[0].Ofs_y", "Atd[0].Ofs_z", "Atd[0].At_w",
          "Atd[0].At_h", "Atd[0].At_d", "Parts0_pos_y", "Sca_old_x", "Sca_old_z", "Free 0", "Free 2", "Damage_cnt"]}


def script_ops(text):
    """{op: (its length, handler, [(operand, kind, how many, offset)])} from SCRIPT_OPS' lines."""
    out = {}
    for ln in text.split("\n"):
        for k, v in (("AT4", SCRIPT_AT4), ("AT", SCRIPT_AT), ("DOOR", SCRIPT_DOOR), ("ITEM", SCRIPT_ITEM)):
            ln = re.sub(rf" {k}(?= |$)", " " + v.strip(), ln)
        w, at, ops = ln.split(), 1, []
        for f in w[2:]:
            name, _, kind = f.partition(":") if f != "_" else (f"dummy{at}", "", "b")
            n = int(kind[:-1] or 1)
            ops.append((name, kind[-1], n, at))
            at += n * (2 if kind[-1] in "hH" else 1)
        if w:
            out[int(w[0], 16)] = (at, w[1], ops)
    return out


SCRIPT_OPS = script_ops(SCRIPT_OPS)


def script_op_doc(b):
    """An instruction as {op, operands}; a dummy only when it is not 0, a word's number when it has no word."""
    _, name, ops = SCRIPT_OPS[b[0]]
    d = {"op": name if name != "Nop" or not b[0] else f"Nop {b[0]:02X}"}
    for f, kind, n, at in ops:
        v = struct.unpack_from(f">{n}{kind if kind in 'bchH' else 'B'}".replace("b", "B").replace("c", "b"), b, at)
        words = SCRIPT_WORDS.get(kind, ())
        v = words[v[0]] if words and v[0] < len(words) else v[0] if n == 1 else list(v)
        if v or not f.startswith("dummy"):
            d[f] = v
    return d


def script_op_bytes(d):
    """script_op_doc's instruction as bytes; an operand that is missing (a dummy may be) is 0."""
    name, _, op = d["op"].partition(" ")
    op = int(op or "0", 16) if name == "Nop" else next((k for k, v in SCRIPT_OPS.items() if v[1] == name), None)
    if op is None:
        raise ValueError(f"no script instruction is called {name!r}")
    size, _, ops = SCRIPT_OPS[op]
    known = {"op"} | {f for f, _, _, _ in ops}
    if set(d) - known or any(f not in d for f in known if f != "op" and not f.startswith("dummy")):
        raise ValueError(f"script instruction {d}: its operands are {sorted(known - {'op'})}")
    b = bytearray([op]) + bytes(size - 1)
    for f, kind, n, at in ops:
        v = d.get(f, 0)
        v = [SCRIPT_WORDS[kind].index(v)] if isinstance(v, str) else v if isinstance(v, list) else [v]
        struct.pack_into(f">{n}{kind if kind in 'bchH' else 'B'}".replace("b", "B").replace("c", "b"), b, at, *v)
    return bytes(b)


def script_functions(data):
    """[[(opcode name, bytes)] per function] of a room script, or None: big-endian halfword offsets
    (the first is the table's size), each function running to the next one's start (the last to
    the file's end) and walking exactly there with SCRIPT_OPS' lengths."""
    if not data or len(data) < 3:
        return None
    first = struct.unpack_from(">H", data, 0)[0]
    if first < 2 or first % 2 or first >= len(data):
        return None
    offs = [struct.unpack_from(">H", data, k)[0] for k in range(0, first, 2)] + [len(data)]
    if offs[0] != first or any(b < a for a, b in zip(offs, offs[1:])):
        return None
    out = []
    for a, b in zip(offs, offs[1:]):
        ins, pc = [], a
        while pc < b:
            if data[pc] not in SCRIPT_OPS:
                return None
            n, name, _ = SCRIPT_OPS[data[pc]]
            ins.append((name, data[pc:pc + n]))
            pc += n
        if pc != b:
            return None
        out.append(ins)
    return out


EVENT_SCRIPT_TABLE = 0x80131F48  # Door_init: halfword ids of scripts run from *0x80114ECC


def event_script_ids(rom):
    """The ids EVENT_SCRIPT_TABLE names, up to its first 0."""
    o1, load = overlay_data(rom, 1)
    out, a = set(), EVENT_SCRIPT_TABLE
    while struct.unpack_from(">H", o1, a - load)[0]:
        out.add(struct.unpack_from(">H", o1, a - load)[0])
        a += 2
    return out


def script_to_json(data):
    """A room script as JSON: its events, a line per instruction (script_op_doc)."""
    import json
    note = ("events: a list per event (Gosub, Evt_exec and Evt_chain call one by its number), an instruction a line: op, "
            "its handler in Sce_jmp_tbl, then the operands. offset counts bytes from the next instruction (Else_ck and "
            "Goto: from their own start); var is one of G's script variables (F_atari on); dummyN is byte N, which no "
            "handler reads. pack writes the events' offsets, then the bytes")
    events = ",\n".join("  [\n" + ",\n".join("   " + json.dumps(script_op_doc(b)) for _, b in ins) + "\n  ]"
                       if ins else "  []" for ins in script_functions(data))
    return ("{\n" + f' "format": "RE2 room script (sce1.cpp, sce2.cpp)",\n "note": {json.dumps(note)},\n'
            + f' "events": [\n{events}\n ]\n' + "}")


def json_to_script(text):
    import json
    body = [b"".join(script_op_bytes(d) for d in ins) for ins in json.loads(text)["events"]]
    at, table = 2 * len(body), b""
    for b in body:
        table += struct.pack(">H", at)
        at += len(b)
    return table + b"".join(body)


# Set_room's tables (room.cpp) in overlay 1, seven pointers each, a stage's: gRoomRidFiles and so on, to a file's number a room
ROOM_TABLES = {"rid": 0x801290E4, "rvd": 0x80129204, "lit": 0x80129564,
               "flr": 0x80129444, "sca": 0x80129684, "blk": 0x80129324}
# and the kinds that are not tables of records: messages, sounds (gRoomEdtFiles), scripts (gRoomScdxFiles, gRoomScdFiles_Leon and
# _Claire), movement data (gRoomRbjFiles_Leon and _Claire), and PR2, the pictures laid over the background, whose stages point on
# to a list a room, a file's number a camera
ROOM_ID_TABLES = {**ROOM_TABLES, "msg": 0x80129B0C, "edt": 0x801123A8, "scdx": 0x801297A4, "scd_leon": 0x801298C4,
                  "scd_claire": 0x801299E4, "rbj_leon": 0x80129C2C, "rbj_claire": 0x80129D4C, "pr2": 0x80112284}
# kind: (record size, fields as (name, big-endian struct format), what ends the file, header). The names are the members of the
# C structures (ROOM_STRUCTS; FLR's X to D are its BOX rect, SCA's header is SCA_HEAD).
# The end: "count" (the record count as a word), "" (nothing), "keep2" (two bytes kept in the
# JSON), or the hex bytes pack writes. The header: (its fields, bias, the field that is records + bias).
ROOM_LAYOUTS = {
    "rid": (32, (("end_flg", "H"), ("ViewR", "H"), ("View_p", "3i"), ("View_r", "3i"), ("pSp", "i")), "count", None),
    "rvd": (20, (("Be_flg", "B"), ("nFloor", "B"), ("Fcut", "B"), ("Tcut", "B"), ("Xz", "8h")), "ffffffff", None),
    "lit": (40, (("Mag", "B"), ("Mode", "3B"), ("Col", "9B"), ("Ambient", "3B"), ("Pos", "9h"), ("L", "3H")), "", None),
    "flr": (12, (("X", "h"), ("Z", "h"), ("W", "H"), ("D", "H"), ("pad8", "B"), ("surface", "B"), ("floor_no", "h")), "keep2",
            ((("count", "h"),), 0, "count")),
    "sca": (16, (("X", "h"), ("Z", "h"), ("W", "H"), ("D", "H"), ("Id", "H"), ("Type", "H"), ("Floor", "I")), "",
            ((("Cx", "h"), ("Cz", "h"), ("Num", "i"), ("Ceiling", "i"), ("padC", "4B")), 1, "Num")),
    "blk": (12, (("x0", "h"), ("z0", "h"), ("x1", "h"), ("z1", "h"), ("Dir_bit", "2B"), ("links", "H")), "",
            ((("count", "H"), ("reserved", "H")), 0, "count"))}
ROOM_STRUCTS = {"rid": "RCUT", "rvd": "VCUT", "lit": "LIGHT_CUT_DATA", "flr": "FloorZone", "sca": "SCA_DATA", "blk": "RoomArea"}
ROOM_NAMES = {"rid": "cameras (RID)", "rvd": "camera switch zones (RVD)", "lit": "lights per camera (LIT)",
              "flr": "floors: what they sound like, and which floor (FLR)", "sca": "collision (SCA)",
              "blk": "areas the enemies find their way through (BLK)"}


def room_ids(rom):
    """{kind: the files ROOM_ID_TABLES' lists name}. 0 and FFFF are none. A list goes on to where another, or a table of
    pointers, starts."""
    o1, load = overlay_data(rom, 1)
    H = lambda a: struct.unpack_from(">H", o1, a - load)[0]
    W = lambda a: struct.unpack_from(">I", o1, a - load)[0]
    lists = {kind: [W(table + 4 * stage) for stage in range(7)] for kind, table in ROOM_ID_TABLES.items()}
    starts = {*ROOM_ID_TABLES.values()}.union(*lists.values())
    rooms = []
    for a in lists["pr2"]:
        while W(a) >= 0x80000000 and a != ROOM_ID_TABLES["pr2"]:  # FFFFFFFF: no such room
            rooms.append(W(a))
            a += 4
    lists["pr2"] = [a for a in rooms if a != 0xFFFFFFFF]
    starts = sorted(starts.union(lists["pr2"]))
    return {kind: {H(at) for a in ls for at in range(a, starts[bisect.bisect_right(starts, a)], 2)} - {0, 0xFFFF}
            for kind, ls in lists.items()}


ANIM_BASE = 1179  # asset_load_pair_list adds it to both halves of an entry's first word


def anim_list(data):
    """[(composite file, sequence file, objects)] of a room animation list, or None unless the file is exactly
    a word count and its entries."""
    if len(data) < 4 or len(data) != 4 + 8 * struct.unpack_from(">I", data, 0)[0]:
        return None
    out = []
    for k in range(len(data) // 8):
        w0, w1 = struct.unpack_from(">II", data, 4 + 8 * k)
        out.append(((w0 >> 16) + ANIM_BASE, (w0 & 0xFFFF) + ANIM_BASE, w1))
    return out


def anim_list_to_json(data):
    doc = {"format": "RE2 room animation list (asset_load_pair_list): per entry the ids of a composite and a sequence file "
                     "(stored - 1179) and the objects that use them (Rbj_set): a bit each, 0 the player, n enemy n, "
                     "31 the player while Status_flg has 0x02000000",
           "entries": [{"composite": i, "clips": c, "objects": f"0x{u:X}"} for i, c, u in anim_list(data)]}
    return json_rows(doc, ("entries",))


def json_to_anim_list(text):
    import json
    es = json.loads(text)["entries"]
    return struct.pack(">I", len(es)) + b"".join(
        struct.pack(">HHI", e["composite"] - ANIM_BASE, e["clips"] - ANIM_BASE, int(e["objects"], 16)) for e in es)


def room_anim_ids(rom):
    ids = room_ids(rom)
    return ids["rbj_leon"] | ids["rbj_claire"]


def room_files(rom, kind):
    """The roomfiles mode: each file KIND's table names, its size and first 24 bytes."""
    ids = sorted(room_ids(rom)[kind])
    _, _, _, ents = asset_directory(rom)
    byid = {e[0]: e for e in ents}
    sizes = {}
    for i in ids:
        data = asset_decode(rom, *byid[i][1:4])
        sizes[len(data)] = sizes.get(len(data), 0) + 1
        print(f"{i:5} {len(data):7}  {data[:24].hex(' ', 4)}  ...  {data[-4:].hex()}")
    print(f"roomfiles {kind}: {len(ids)} ids, ids {ids[0]}-{ids[-1]}; most common sizes "
          + ", ".join(f"{s}x{n}" for s, n in sorted(sizes.items(), key=lambda x: -x[1])[:6]))
    return 0


def room_unpack(fields, data, at):
    """{name: value} of FIELDS read big-endian from DATA at AT, and the offset after them."""
    out = {}
    for name, f in fields:
        v = struct.unpack_from(">" + f, data, at)
        at += struct.calcsize(">" + f)
        out[name] = v[0] if len(v) == 1 else list(v)
    return out, at


def room_pack(fields, values):
    return b"".join(struct.pack(">" + f, *(values[name] if isinstance(values[name], list) else [values[name]]))
                    for name, f in fields)


CHARMAP = os.path.join(ROOT, "charmap.txt")
_CHARMAP = {}


def charmap(sheet=""):
    """A sheet of charmap.txt, the messages' or [CONFIG] or [ENDING]: ({bytes: text}, {text: bytes}, {command: its byte})."""
    if not _CHARMAP:
        with open(CHARMAP, encoding="utf-8") as f:
            parts = re.split(r"^\[(\w+)\]$", f.read(), flags=re.M)
        for name, lines in zip(["", *parts[1::2]], parts[::2]):
            shown, codes, commands = _CHARMAP.setdefault(name, ({}, {}, {}))
            for m in re.finditer(r"^'((?:\\.|[^'\n])+)' = ((?:0x[0-9A-F]{2} ?)+)(\*)?", lines, re.M):
                text = m.group(1).replace("\\n", "\n").replace("\\'", "'").replace('\\"', '"')
                b = bytes(int(x, 16) for x in m.group(2).split())
                if m.group(3):
                    commands[text[1:-1]] = b[0]
                else:
                    codes[text] = b
                    shown.setdefault(b, text)
    return _CHARMAP[sheet]


def game_text(b, sheet=""):
    """The game's own letters as text: charmap.txt's characters, {PAGE 0} for a command and its number, {EF 9B} for
    bytes that have no letter there."""
    shown, _, commands = charmap(sheet)
    named = {code: name for name, code in commands.items()}
    out, i = [], 0
    while i < len(b):
        if b[i] in named:
            out.append("{%s %d}" % (named[b[i]], b[i + 1]) if i + 1 < len(b) else "{%s}" % named[b[i]])
            i += 2
            continue
        n = 2 if b[i] in (0xEE, 0xEF, 0xF0) and i + 1 < len(b) else 1
        text = shown.get(bytes(b[i:i + n])) or "{%s}" % bytes(b[i:i + n]).hex(" ").upper()
        if text == "-" and out and re.match(r"[\u3041-\u30fc]", out[-1]):  # a long vowel: the same letter
            text = "\u30fc"
        out.append(text)
        i += n
    return "".join(out)


def game_bytes(text, sheet=""):
    """game_text the other way."""
    _, codes, commands = charmap(sheet)
    out = bytearray()
    for m in re.finditer(r"\{([^{}]*)\}|(.)", text, re.S):
        name = m.group(1)
        if m.group(0) in codes:
            out += codes[m.group(0)]
        elif name is None:
            raise ValueError(f"charmap.txt has no {m.group(0)!r}: {text[:60]!r}")
        elif name.split(" ")[0] in commands:
            out += bytes([commands[name.split(" ")[0]], *(int(x) for x in name.split(" ")[1:])])
        else:
            out += bytes.fromhex(name)
    return bytes(out)


def msg_split(data):
    """([message bytes], tail) of a MSG file, or None when its offset table does not describe it."""
    if len(data) < 2:
        return None
    first = struct.unpack_from("<H", data, 0)[0]
    if first < 2 or first % 2 or first > len(data):
        return None
    offs = list(struct.unpack_from(f"<{first // 2}H", data, 0))
    if offs != sorted(offs) or len(set(offs)) != len(offs) or offs[-1] >= len(data):
        return None
    end = data.find(b"\xFE", offs[-1])
    if end < 0:  # the reader also stops at 0xFB, the choice
        end = data.find(b"\xFB", offs[-1])
    if end < 0:
        return None
    stops = offs[1:] + [end + 1]
    return [data[a:b] for a, b in zip(offs, stops)], data[end + 1:]


def msg_to_json(data):
    msgs, tail = msg_split(data)
    doc = {"format": "RE2 room messages (MSG), written with charmap.txt's letters and commands; "
                     "pack writes the little-endian offset table",
           "messages": [game_text(m) for m in msgs], "tail": tail.hex()}
    return json_rows(doc, ("messages",))


def json_to_msg(text):
    import json
    doc = json.loads(text)
    body = [game_bytes(m) for m in doc["messages"]]
    at, table = 2 * len(body), b""
    for b in body:
        table += struct.pack("<H", at)
        at += len(b)
    return table + b"".join(body) + bytes.fromhex(doc["tail"])


def sampledir_to_json(data):
    """The sample directory (asset 1982) as JSON, or None unless it is SDIR_DATA records and FFFFFFFF."""
    if len(data) < 4 or (len(data) - 4) % 28 or data[-4:] != b"\xFF" * 4:
        return None
    rows = []
    for k in range((len(data) - 4) // 28):
        ident, uses, offset, addr, info, length, loop, looplen = struct.unpack_from(">HH6I", data, 28 * k)
        if uses or addr:
            return None
        rows.append({"id": ident, "offset": offset, "key": info >> 24, "rate": info & 0xFFFFFF, "type": length >> 24,
                     "length": length & 0xFFFFFF, "loop_offset": loop, "loop_length": looplen})
    doc = {"format": "RE2 sample directory (musyx.h's SDIR_DATA): key is the note the sample was recorded at; pack "
                     "writes the use count and address as 0, and FFFFFFFF after the last", "samples": rows}
    return json_rows(doc, ("samples",))


def json_to_sampledir(text):
    import json
    return b"".join(struct.pack(">HH6I", r["id"], 0, r["offset"], 0, r["key"] << 24 | r["rate"],
                                r["type"] << 24 | r["length"], r["loop_offset"], r["loop_length"])
                    for r in json.loads(text)["samples"]) + b"\xFF" * 4


SND_PROJ, SND_POOL = 1980, 1981  # Snd_sys_init's "SND_PROJ" and "SND_POOL"
SNDPROJ_ORDER = (0, 2, 3, 4, 1, 5, 6, 7)  # the blocks' order in every record (measured)
SNDPROJ_LISTS = ("macros", "samples", "curves", "keymaps", "layers")

# The sound library's records, with the names of musyx.h's structures. A name ending in 0 is always 0 and stays out of
# the JSON; "end" is a list's last entry, all FF.
SND_PAGE = (("macro", "H"), ("prio", "B"), ("maxVoices", "B"), ("chan", "B"), ("index", "B"), ("pad0", "H"))
SND_FX = (("id", "H"), ("macro", "H"), ("maxVoices", "B"), ("priority", "B"), ("volume", "B"), ("panning", "B"),
          ("key", "B"), ("vGroup", "B"), ("pad0", "H"))
SND_CHANNEL = (("program", "B"), ("volume", "B"), ("panning", "B"), ("reverb", "B"), ("chorus", "B"), ("pad0", "B"),
               ("pad1_0", "H"))
SND_KEYMAP = (("id", "H"), ("transpose", "b"), ("panning", "B"), ("prioOffset", "h"), ("reserved0", "H"))
SND_LAYER = (("id", "H"), ("keyLow", "B"), ("keyHigh", "B"), ("transpose", "b"), ("volume", "B"), ("prioOffset", "h"),
             ("panning", "B"), ("reserved0", "B"), ("reserved1_0", "H"))
# A sound macro's commands (macHandleActive's switch), by the low 7 bits of its first word
SND_MACRO_OPS = {
    0x00: "End", 0x01: "Return", 0x02: "IfKey", 0x03: "IfVelocity", 0x04: "Wait", 0x05: "Loop", 0x06: "Gosub",
    0x07: "WaitMs", 0x08: "PlayMacro", 0x09: "SendKeyOff", 0x0A: "IfModulation", 0x0B: "SetPianoPanning",
    0x0C: "SetADSR", 0x0D: "ScaleVolume", 0x0E: "SetPanning", 0x0F: "Envelope", 0x10: "StartSample", 0x11: "StopSample",
    0x12: "KeyOff", 0x13: "IfRandom", 0x14: "FadeIn", 0x17: "RandomKey", 0x18: "AddKey", 0x19: "SetKey", 0x1A: "LastKey",
    0x1B: "Portamento", 0x1C: "Vibrato", 0x1D: "PitchSweep1", 0x1E: "PitchSweep2", 0x1F: "SetPitch", 0x28: "TrapEvent",
    0x29: "UntrapEvent", 0x30: "AddAgeCounter", 0x31: "SetAgeCounter", 0x32: "SendFlag", 0x33: "SetPitchWheelRange",
    0x34: "ScaleReverb", 0x35: "SetPitchbendAfterKeyOff", 0x36: "SetPriority", 0x37: "AddPriority",
    0x38: "SetAgeCounterSpeed", 0x39: "SetAgeCounterByVolume", 0x40: "SelectVolume", 0x41: "SelectPanning",
    0x42: "SelectPitchBend", 0x43: "SelectModulation", 0x44: "SelectPedal", 0x45: "SelectPortamento",
    0x46: "SelectReverb", 0x47: "SelectSurroundPanning", 0x48: "SelectDoppler", 0x50: "SetupLFO", 0x60: "AddVars",
    0x61: "SubVars", 0x62: "MulVars", 0x63: "DivVars", 0x64: "AddImmediate", 0x65: "SetVar", 0x70: "IfVarEqual",
    0x71: "IfVarLess"}


def snd_rows(fields, b):
    """B as FIELDS records, or None when it does not split into them or a field that is always 0 is not."""
    form = ">" + "".join(f for _, f in fields)
    n, out = struct.calcsize(form), []
    if len(b) % n:
        return None
    for at in range(0, len(b), n):
        if b[at:at + n] == b"\xFF" * n:
            out.append("end")
            continue
        r = dict(zip((k for k, _ in fields), struct.unpack_from(form, b, at)))
        if any(v for k, v in r.items() if k.endswith("0")):
            return None
        out.append({k: v for k, v in r.items() if not k.endswith("0")})
    return out


def snd_rows_bytes(fields, rows):
    form = ">" + "".join(f for _, f in fields)
    return b"".join(b"\xFF" * struct.calcsize(form) if r == "end" else
                    struct.pack(form, *(r.get(k, 0) if k.endswith("0") else r[k] for k, _ in fields)) for r in rows)


def snd_midi_setups(b):
    """A song group's MIDISETUPs, or None: a song id and 16 channels each, up to an id of FFFF."""
    out, at = [], 0
    while at + 132 <= len(b):
        song, zero = struct.unpack_from(">HH", b, at)
        rows = snd_rows(SND_CHANNEL, b[at + 4:at + 132])
        if zero or rows is None or "end" in rows:
            return None
        out.append({"songId": song, "channels": rows})
        at += 132
    return out if b[at:] == b"\xFF" * 4 else None


def snd_macro_text(b):
    """A sound macro's commands: a name (or the number, for one the game does not know) and its 7 bytes in the order the
    game reads them, each word's low byte first."""
    out = []
    for at in range(0, len(b), 8):
        raw = b[at:at + 4][::-1] + b[at + 4:at + 8][::-1]
        name = SND_MACRO_OPS.get(raw[0]) or f"0x{raw[0]:02X}"
        out.append(name + (" " + raw[1:].hex(" ").upper() if any(raw[1:]) else ""))
    return out


def snd_macro_bytes(rows):
    codes, out = {v: k for k, v in SND_MACRO_OPS.items()}, b""
    for r in rows:
        name, _, args = r.partition(" ")
        args = bytes.fromhex(args).ljust(7, b"\0")
        if len(args) > 7:
            raise ValueError(f"{r}: a sound macro's command has 7 bytes after its name")
        raw = bytes([codes[name] if name in codes else int(name, 16)]) + args
        out += raw[:4][::-1] + raw[4:][::-1]
    return out


def _hex_rows(b, n):
    return [b[i:i + n].hex() for i in range(0, len(b), n)]


def _id_list(b):
    """The halfwords before the first FFFF, or None; the bytes after it must be FFFF to 4."""
    hw = [struct.unpack_from(">H", b, i)[0] for i in range(0, len(b) - 1, 2)]
    if 0xFFFF not in hw:
        return None
    ids = hw[:hw.index(0xFFFF)]
    return ids if _id_bytes(ids) == b else None


def _id_bytes(ids):
    n = len(ids) + 1 + (len(ids) + 1) % 2
    return struct.pack(f">{n}H", *ids, *[0xFFFF] * (n - len(ids)))


def sndproj_to_json(data):
    """SND_PROJ (asset 1980) as JSON, or None unless every group record splits as
    sndPushGroup (s_data.c) reads it, its blocks in SNDPROJ_ORDER."""
    groups, at = [], 0
    while True:
        if at + 4 > len(data):
            return None
        size = struct.unpack_from(">I", data, at)[0]
        if size == 0xFFFFFFFF:
            break
        if size < 8 or at + size > len(data):
            return None
        gid, typ = struct.unpack_from(">HH", data, at + 4)
        if typ not in (0, 1):
            return None
        no = 8 if typ == 0 else 6
        rec = data[at + 8:at + size]
        offs = struct.unpack_from(f">{no}I", rec, 0)
        order = [k for k in SNDPROJ_ORDER if k < no]
        bounds = [offs[k] for k in order] + [len(rec)]
        if bounds[0] != 4 * no or bounds != sorted(bounds):
            return None
        blk = {k: rec[bounds[i]:bounds[i + 1]] for i, k in enumerate(order)}
        g = {"id": gid, "type": typ}
        for k, key in enumerate(SNDPROJ_LISTS):
            g[key] = _id_list(blk[k])
            if g[key] is None:
                return None
        if typ == 1:
            count, zero = struct.unpack_from(">HH", blk[5], 0) if len(blk[5]) >= 4 else (-1, 0)
            if zero or len(blk[5]) != 4 + 12 * count:
                return None
            g["fx"] = snd_rows(SND_FX, blk[5][4:])
        else:
            g["pages"], g["drum_pages"] = snd_rows(SND_PAGE, blk[5]), snd_rows(SND_PAGE, blk[6])
            g["midi_setups"] = snd_midi_setups(blk[7])
        if None in g.values():
            return None
        groups.append(g)
        at += size
    doc = {"format": "RE2 SND_PROJ, the sound library's groups (sndPushGroup): type 0 has songs (pages by program, "
                     "drum_pages the same for channel 9, the drums, a midi_setup per song), type 1 sound effects (fx); the lists name what "
                     "each uses in SND_POOL and the sample directory; pack writes each record's size and block offsets, pads "
                     "the id lists with FFFF and ends the chain with FFFFFFFF",
           "groups": groups, "tail": data[at + 4:].hex()}
    return json_rows(doc, ("groups",))


def json_to_sndproj(text):
    import json
    doc = json.loads(text)
    out = []
    for g in doc["groups"]:
        no = 8 if g["type"] == 0 else 6
        blk = {k: _id_bytes(g[key]) for k, key in enumerate(SNDPROJ_LISTS)}
        if g["type"] == 1:
            blk[5] = struct.pack(">HH", len(g["fx"]), 0) + snd_rows_bytes(SND_FX, g["fx"])
        else:
            blk[5], blk[6] = snd_rows_bytes(SND_PAGE, g["pages"]), snd_rows_bytes(SND_PAGE, g["drum_pages"])
            blk[7] = b"".join(struct.pack(">HH", m["songId"], 0) + snd_rows_bytes(SND_CHANNEL, m["channels"])
                              for m in g["midi_setups"]) + b"\xFF" * 4
        offs, at = [0] * no, 4 * no
        for k in (k for k in SNDPROJ_ORDER if k < no):
            offs[k] = at
            at += len(blk[k])
        body = struct.pack(f">{no}I", *offs) + b"".join(blk[k] for k in SNDPROJ_ORDER if k < no)
        out.append(struct.pack(">IHH", 8 + len(body), g["id"], g["type"]) + body)
    return b"".join(out) + b"\xFF" * 4 + bytes.fromhex(doc["tail"])


SNDPOOL_SECTIONS = ("macros", "curves", "keymaps", "layers")


def sndpool_to_json(data):
    """SND_POOL (asset 1981) as JSON, or None unless its four sections are object chains that end
    where the next section starts (section 3's objects: their entry count agreeing with the size)."""
    if len(data) < 16:
        return None
    heads = list(struct.unpack_from(">4I", data, 0)) + [len(data)]
    if heads[0] != 16 or heads != sorted(heads):
        return None
    sections = []
    for s in range(4):
        objs, at = [], heads[s]
        while True:
            if at + 4 > heads[s + 1]:
                return None
            size = struct.unpack_from(">I", data, at)[0]
            if size == 0xFFFFFFFF:
                break
            if size < 8 or at + size > heads[s + 1]:
                return None
            oid, zero = struct.unpack_from(">HH", data, at + 4)
            body = data[at + 8:at + size]
            o = {"id": oid}
            if s == 0 and len(body) % 8 == 0:
                o["commands"] = snd_macro_text(body)
            elif s == 1 and len(body) == 8:
                o.update(zip(("attack", "decay", "sustain", "release"), struct.unpack("<4H", body)))
            elif s == 2:
                o["keys"] = snd_rows(SND_KEYMAP, body)
            elif s == 3 and len(body) >= 4 and len(body) == 4 + 12 * struct.unpack_from(">I", body, 0)[0]:
                o["layers"] = snd_rows(SND_LAYER, body[4:])
            if zero or len(o) == 1 or None in o.values():
                return None
            objs.append(o)
            at += size
        if at + 4 != heads[s + 1]:
            return None
        sections.append(objs)
    doc = {"format": "RE2 SND_POOL, what SND_PROJ's lists name: macros (a command and its bytes in the order the "
                     "game reads them, left out when all 0), curves (an envelope: milliseconds, and the sustain level of 0x1000), "
                     "keymaps (an entry a key) and layers; id 65535 in one is no sound; pack writes the section "
                     "offsets, sizes, counts and FFFFFFFF ends"}
    doc.update(zip(SNDPOOL_SECTIONS, sections))
    return json_rows(doc, SNDPOOL_SECTIONS)


def json_to_sndpool(text):
    import json
    doc = json.loads(text)
    secs = []
    for s in range(4):
        b = b""
        for o in doc[SNDPOOL_SECTIONS[s]]:
            if s == 0:
                body = snd_macro_bytes(o["commands"])
            elif s == 1:
                body = struct.pack("<4H", o["attack"], o["decay"], o["sustain"], o["release"])
            elif s == 2:
                body = snd_rows_bytes(SND_KEYMAP, o["keys"])
            else:
                body = struct.pack(">I", len(o["layers"])) + snd_rows_bytes(SND_LAYER, o["layers"])
            b += struct.pack(">IHH", 8 + len(body), o["id"], 0) + body
        secs.append(b + b"\xFF" * 4)
    heads, at = [], 16
    for b in secs:
        heads.append(at)
        at += len(b)
    return struct.pack(">4I", *heads) + b"".join(secs)


ESP_TABLE = 0x800EBAD0  # gEffectFiles (Esp_data_set0): an effect's number -> its asset id


def esp_ids(rom):
    """The ids ESP_TABLE names (FFFF none), up to its first 0."""
    o1, load = overlay_data(rom, 1)
    out, a = set(), ESP_TABLE
    while struct.unpack_from(">H", o1, a - load)[0]:
        out.add(struct.unpack_from(">H", o1, a - load)[0])
        a += 2
    return out - {0xFFFF}


# the structures SSEQUENCE, SPRITEGp and MSEQUENCE
ESP_FRAME = (("pGp", "B"), ("nSpr", "B"), ("Time", "B"), ("Twh", "B"), ("Hotx", "h"), ("Hoty", "h"))
ESP_SPRITE = (("u", "B"), ("v", "B"), ("x", "b"), ("y", "b"))
ESP_MOVE = (("Routine0", "B"), ("Routine1", "B"), ("Free0", "B"), ("Free1", "B"), ("Transx", "h"), ("Transy", "h"),
            ("Add_x", "b"), ("Add_y", "b"), ("Add_z", "b"), ("Free2", "B"), ("Speed_x", "h"), ("Speed_y", "h"),
            ("Speed_z", "h"), ("Free3", "h"), ("Free4", "h"), ("Free5", "h"))


def esp_moves(b):
    """An effect file's movements, B from the eight offsets on: per movement (None where the offset is 0) its parts,
    each a list of ESP_MOVE steps. None unless they lie end to end and fill B."""
    form, at, out = "<" + "".join(f for _, f in ESP_MOVE), 16, []
    for o in struct.unpack_from("<8H", b, 0):
        if not o:
            out.append(None)
            continue
        if 4 * o != at or at + 4 > len(b):
            return None
        parts, count = [], struct.unpack_from("<I", b, at)[0]
        at += 4
        for _ in range(count):
            if at + 4 > len(b) or at + 4 + 24 * struct.unpack_from("<I", b, at)[0] > len(b):
                return None
            n = struct.unpack_from("<I", b, at)[0]
            parts.append([dict(zip((k for k, _ in ESP_MOVE), struct.unpack_from(form, b, at + 4 + 24 * i)))
                          for i in range(n)])
            at += 4 + 24 * n
        out.append(parts)
    return out if at == len(b) else None


def esp_moves_bytes(moves):
    form, body, offsets = "<" + "".join(f for _, f in ESP_MOVE), b"", []
    for parts in moves:
        offsets.append(4 + len(body) // 4 if parts is not None else 0)
        if parts is not None:
            body += struct.pack("<I", len(parts)) + b"".join(
                struct.pack("<I", len(p)) + b"".join(struct.pack(form, *(r[k] for k, _ in ESP_MOVE)) for r in p)
                for p in parts)
    return struct.pack("<8H", *offsets) + body


def esp_to_json(data):
    """An effect sprite animation block as JSON, or None when its counts do not fit the file."""
    if len(data) < 24:
        return None
    nf, ns, clut, page = struct.unpack_from("<4H", data, 0)
    mo = 8 + 8 * nf + 4 * ns
    moves = esp_moves(data[mo:-4]) if mo + 20 <= len(data) else None
    if moves is None or data[-4:] != struct.pack("<I", len(data) - 4):
        return None
    un = lambda fields, at: dict(zip((k for k, _ in fields),
                                     struct.unpack_from("<" + "".join(f for _, f in fields), data, at)))
    doc = {"format": "RE2 effect (the PlayStation version's ESP block, little-endian): Clut and Tpage "
                     "are the PlayStation's; frames (Time long, nSpr sprites from sprite pGp on, each Twh dots wide); "
                     "movements, eight of them, null where there is none: per movement its parts, per part its steps. "
                     "Esp_call picks the movement; pack writes the counts, the offsets and the last word, the file's "
                     "length without it",
           "Clut": clut, "Tpage": page,
           "frames": [un(ESP_FRAME, 8 + 8 * k) for k in range(nf)],
           "sprites": [un(ESP_SPRITE, 8 + 8 * nf + 4 * k) for k in range(ns)],
           "movements": moves}
    return json_rows(doc, ("frames", "sprites", "movements"))


def json_to_esp(text):
    import json
    d = json.loads(text)
    pk = lambda fields, r: b"".join(struct.pack("<" + f, r[k]) for k, f in fields)
    out = (struct.pack("<4H", len(d["frames"]), len(d["sprites"]), d["Clut"], d["Tpage"])
           + b"".join(pk(ESP_FRAME, r) for r in d["frames"]) + b"".join(pk(ESP_SPRITE, r) for r in d["sprites"])
           + esp_moves_bytes(d["movements"]))
    return out + struct.pack("<I", len(out))


# bank: the halfword id table its loader reads (Snd_sys_arms_set, Snd_sys_enem_set, Snd_sys_core_set; ovl001)
SLOT_TABLES = {1: 0x80115E04, 3: 0x80116F08, 4: 0x80115F78}
SLOT_IDS_EXTRA = set(range(0x657, 0x65D))  # Die_snd_trans's bank 1 tables, ids as immediates
ID_KIND = 4054  # load_cut_kind_table loads it into gCutKindTable (0x1D9 words)


def idkind_to_json(data):
    """Asset 4054 as JSON: per word its 29-bit id and 3-bit kind (lookup_cut_kind)."""
    if len(data) != 4 * 0x1D9:
        return None
    rows = [[w & 0x1FFFFFFF, w >> 29] for w in struct.unpack(">473I", data)]
    return json_rows({"format": "RE2 id/kind table (gCutKindTable): [id, kind], sorted by id; "
                                "lookup_cut_kind binary-searches it", "entries": rows}, ("entries",))


def json_to_idkind(text):
    import json
    entries = sorted(json.loads(text)["entries"])
    if len(entries) != 0x1D9:
        raise ValueError(f"{len(entries)} entries; gCutKindTable has room for {0x1D9}, and lookup_cut_kind searches all of them")
    return b"".join(struct.pack(">I", k << 29 | i) for i, k in entries)


def slot_table_ids(rom):
    """The ids SLOT_TABLES name, each table up to its first halfword 0 or 0x8000 and up."""
    o1, load = overlay_data(rom, 1)
    out = set()
    for tab in SLOT_TABLES.values():
        a = tab
        while 0 < struct.unpack_from(">H", o1, a - load)[0] < 0x8000:
            out.add(struct.unpack_from(">H", o1, a - load)[0])
            a += 2
    return out | SLOT_IDS_EXTRA


def edt_to_json(data):
    """An EDT room file (48 sound slots) or a bank's slot table, a word a slot (FFFFFFFF empty),
    as JSON, or None."""
    if not data or len(data) % 4:
        return None
    slots = []
    for k in range(len(data) // 4):
        b0, b1, b2, b3 = data[4 * k:4 * k + 4]
        if (b0, b1, b2, b3) == (0xFF,) * 4:
            slots.append(None)
            continue
        slots.append({"bank": b0 & 0x7F if b0 & 0x80 else None, "program": b1 & 0x7F, "tone": b2 >> 4,
                      **({"program_bit7": 1} if b1 & 0x80 else {}),
                      "priority": b2 & 7, "equal_refused": b2 >> 3 & 1, "channel": b3 & 0x1F,
                      "extra_channels": b3 >> 5})
    doc = {"format": "RE2 sound slots (EDT layout): per slot null (FFFFFFFF, empty) or the word the "
                     "game's readers take apart (Snd_se_stad): bank (set: replaces the "
                     "bank), program (byte 1; a few have bit 7, which the game drops), "
                     "tone (byte 2 bits 4-7), priority (bits 0-2), "
                     "equal_refused (bit 3), channel (byte 3 bits 0-4), extra_channels (bits 5-7)",
           "slots": slots}
    return json_rows(doc, ("slots",))


def json_to_edt(text):
    import json
    out = b""
    for s in json.loads(text)["slots"]:
        if s is None:
            out += b"\xFF" * 4
            continue
        out += bytes((0 if s["bank"] is None else 0x80 | s["bank"],
                      s.get("program_bit7", 0) << 7 | s["program"],
                      s["tone"] << 4 | s["equal_refused"] << 3 | s["priority"],
                      s["extra_channels"] << 5 | s["channel"]))
    return out


def song_stream_read(b, o):
    """A pitch or mod wheel stream at O: [[time delta, value delta], ...] and the offset after its
    80 00 end. Each number is 1 byte, or 2 when its first byte has bit 7 (the value signed: 7 or
    15 bits)."""
    out = []
    while b[o:o + 2] != b"\x80\x00":
        pair = []
        for bits in (0, 1):
            if b[o] & 0x80:
                v, o = (b[o] & 0x7F) << 8 | b[o + 1], o + 2
                pair.append(v - 0x8000 if bits and v & 0x4000 else v)
            else:
                v, o = b[o], o + 1
                pair.append(v - 0x80 if bits and v & 0x40 else v)
        out.append(pair)
    return out, o + 2


def song_stream_bytes(pairs):
    out = b""
    for dt, dv in pairs:
        if not (0 <= dt < 0x8000 and -0x4000 <= dv < 0x4000):
            raise ValueError(f"[{dt}, {dv}]: a wait goes to 32767, a step from -16384 to 16383")
        out += bytes([dt]) if dt < 0x80 else struct.pack(">H", 0x8000 | dt)
        out += bytes([dv & 0x7F]) if -64 <= dv < 64 else struct.pack(">H", 0x8000 | dv & 0x7FFF)
    return out + b"\x80\x00"


def song_events_read(b, o):
    """A region's events at O (snd_seq_play_due_events) and the offset after the end."""
    ev = []
    while True:
        dt, x, y = struct.unpack_from(">HBB", b, o)
        if (x, y) == (0xFF, 0xFF):
            ev.append([dt, "end"])
            return ev, o + 4
        if x & 0x80 and (y in (0, 1) or y & 0x80):
            ev.append([dt, "program", x & 0x7F] if y == 0 else [dt, "control", 130 if y == 1 else y & 0x7F, x & 0x7F])
            o += 4
        elif x or y:
            ev.append([dt, "note", x, y, struct.unpack_from(">H", b, o + 4)[0]])
            o += 6
        else:
            ev.append([dt, "rest"])
            o += 4


def song_parse(b):
    """The song as a dict, or None when its parts do not lie in the order song_bytes writes."""
    if len(b) < 0x118 or struct.unpack_from(">I", b, 0)[0] != 0x18:
        return None
    _, reg, chm, tmp, tempo, loop = struct.unpack_from(">6I", b, 0)
    tracks, o, top = [], 0x118, -1
    for t in struct.unpack_from(">64I", b, 0x18):
        if not t:
            tracks.append(None)
            continue
        if t != o:
            return None
        rows = []
        while o + 12 <= len(b):
            tick, prog, vol, u6, ri = struct.unpack_from(">IBBHh", b, o)
            loop_to, (transpose, velocity_add) = struct.unpack_from(">H", b, o + 10)[0], struct.unpack_from(">2b", b, o + 10)
            o += 12
            if u6:
                return None
            row = {"tick": tick, "program": prog, "volume": vol}
            if ri < 0:
                rows.append({**row, "region": {-1: "end", -2: "loop"}.get(ri, ri), "loop_to": loop_to})
                break
            rows.append({**row, "region": ri, "transpose": transpose, "velocity_add": velocity_add})
            top = max(top, ri)
        else:
            return None
        if not isinstance(rows[-1]["region"], str):
            return None
        tracks.append(rows)
    if o != reg or reg + 4 > len(b):
        return None
    n = (struct.unpack_from(">I", b, reg)[0] - reg) // 4 if top >= 0 else 0
    if n <= top or reg + 4 * n > len(b):
        return None
    o, regions = reg + 4 * n, []
    try:
        for r in struct.unpack_from(f">{n}I", b, reg):
            if r != o:
                return None
            u0, po, mo = struct.unpack_from(">3I", b, r)
            if u0 != 8:
                return None
            rg = {}
            rg["events"], o = song_events_read(b, r + 12)
            for key, so in (("pitch", po), ("mod", mo)):
                if so:
                    if so != o:
                        return None
                    rg[key], o = song_stream_read(b, so)
            if b[o:o + (-o) % 4] != bytes((-o) % 4):
                return None
            o += (-o) % 4
            regions.append(rg)
        if chm != o:
            return None
        o += 64
        changes = None
        if tmp:
            if tmp != o:
                return None
            changes = []
            while struct.unpack_from(">I", b, o)[0] != 0xFFFFFFFF:
                changes.append(list(struct.unpack_from(">II", b, o)))
                o += 8
            o += 4
    except (struct.error, IndexError):
        return None
    if o != len(b):
        return None
    return {"tempo": tempo, "loop_tick": loop, "channels": list(b[chm:chm + 64]),
            "tempo_changes": changes, "tracks": tracks, "regions": regions}


def song_bytes(s):
    """The song's bytes, in the order every cart song has: header, track table, each track's rows,
    region index, regions (header, events, pitch then mod stream, zeros to 4), channel map, tempo
    table."""
    rows = b""
    table = []
    for t in s["tracks"]:
        if t is None:
            table.append(0)
            continue
        table.append(0x118 + len(rows))
        for r in t:
            ri = {"end": -1, "loop": -2}.get(r["region"], r["region"])
            rows += struct.pack(">IBBHh", r["tick"], r["program"], r["volume"], 0, ri)
            rows += struct.pack(">H", r["loop_to"]) if ri < 0 else struct.pack(">2b", r["transpose"], r["velocity_add"])
    reg = 0x118 + len(rows)
    at = reg + 4 * len(s["regions"])
    index, body = [], b""
    for rg in s["regions"]:
        index.append(at + len(body))
        ev = b""
        for e in rg["events"]:
            top = max(e[2:4], default=0) if e[1] != "control" or e[2] != 130 else e[3]
            if not 0 <= min(e[2:4], default=0) <= top < 0x80 or e[1] == "note" and e[2:4] == [0, 0]:
                raise ValueError(f"event {e}: a key, a velocity, a program, a control and its value are 0 to 127 (130 is a control too), and "
                                 "a note's key and velocity are not both 0")
            if e[1] == "end":
                ev += struct.pack(">HH", e[0], 0xFFFF)
            elif e[1] == "program":
                ev += struct.pack(">HBB", e[0], 0x80 | e[2], 0)
            elif e[1] == "control":
                ev += struct.pack(">HBB", e[0], 0x80 | e[3], 1 if e[2] == 130 else 0x80 | e[2])
            elif e[1] == "note":
                ev += struct.pack(">HBBH", e[0], e[2], e[3], e[4])
            elif e[1] != "rest":
                raise ValueError(f"event {e}: it is a note, a control, a program, a rest or the end")
            else:
                ev += struct.pack(">HH", e[0], 0)
        streams, offs = b"", []
        for key in ("pitch", "mod"):
            if key in rg:
                offs.append(at + len(body) + 12 + len(ev) + len(streams))
                streams += song_stream_bytes(rg[key])
            else:
                offs.append(0)
        part = struct.pack(">3I", 8, *offs) + ev + streams
        body += part + bytes((-(at + len(body) + len(part))) % 4)
    chm = at + len(body)
    tail = bytes(s["channels"])
    tmp = 0
    if s["tempo_changes"] is not None:
        tmp = chm + 64
        tail += b"".join(struct.pack(">II", *c) for c in s["tempo_changes"]) + b"\xFF" * 4
    head = struct.pack(">6I", 0x18, reg, chm, tmp, s["tempo"], s["loop_tick"]) + struct.pack(">64I", *table)
    return head + rows + struct.pack(f">{len(index)}I", *index) + body + tail


def song_to_json(data):
    s = song_parse(data)
    if s is None:
        return None
    regions = [{**{k: rg[k] for k in ("pitch", "mod") if k in rg}, "events": rg["events"]}
               for rg in s["regions"]]
    doc = {"format": "RE2 song (the sound library's sequence; layout from its readers snd_seq_run_sections, "
                     "snd_seq_play_due_events and the two wheel ones): tempo, loop_tick, a MIDI channel per track, "
                     "tempo_changes [tick, tempo] or null; per track null or its rows (region: an index "
                     "into regions, or end / loop back to row loop_to; program and volume 255 = none); "
                     "per region its events [delta, note, key, velocity, length] / [delta, program, n] "
                     "/ [delta, control, n, value] / [delta, rest] / [delta, end] and the pitch and mod "
                     "wheel streams [time delta, value delta]",
           "tempo": s["tempo"], "loop_tick": s["loop_tick"], "channels": None,
           "tempo_changes": s["tempo_changes"], "tracks": s["tracks"]}
    import json
    out = json_rows(doc, ("tracks",))[:-2].replace('"channels": null', '"channels": ' + json.dumps(s["channels"]), 1)
    parts = []
    for rg in regions:
        rows = ",\n    ".join(json.dumps(e) for e in rg.pop("events"))
        body = ", ".join(f"{json.dumps(k)}: {json.dumps(v)}" for k, v in rg.items())
        parts.append(f"  {{{body + ', ' if body else ''}\"events\": [\n    {rows}\n  ]}}")
    return out + ",\n \"regions\": [\n" + ",\n".join(parts) + "\n ]\n}"


def json_to_song(text):
    import json
    return song_bytes(json.loads(text))


def room_records(data, kind):
    """(header {name: value}, [record bytes], tail bytes) of a room table file, or None when it does
    not split exactly into its kind's header, records and ending."""
    n, _, tail, head = ROOM_LAYOUTS[kind]
    h = struct.calcsize(">" + "".join(f for _, f in head[0])) if head else 0
    t = {"": 0, "count": 4, "keep2": 2}.get(tail, len(tail) // 2)
    if not data or len(data) < h + t or (len(data) - h - t) % n:
        return None
    k = (len(data) - h - t) // n
    hd = room_unpack(head[0], data, 0)[0] if head else {}
    if head and hd[head[2]] != k + head[1]:
        return None
    if tail == "count" and struct.unpack_from(">I", data, len(data) - 4)[0] != k:
        return None
    if tail not in ("", "count", "keep2") and data[len(data) - t:].hex() != tail:
        return None
    return hd, [data[h + i * n:h + (i + 1) * n] for i in range(k)], data[len(data) - t:] if t else b""


def room_to_json(data, kind):
    n, fields, tail, head = ROOM_LAYOUTS[kind]
    hd, recs, end = room_records(data, kind)
    doc = {"format": f"RE2 room {ROOM_NAMES[kind]}: {n}-byte records ({ROOM_STRUCTS[kind]} in the C)",
           "note": {"count": "pack writes the record count as the file's last word",
                    "": "nothing follows the records",
                    "keep2": "tail: the file's last two bytes, written back as they are"
                    }.get(tail, f"pack writes {tail} after the records"),
           "kind": kind}
    if head:
        doc["header"] = {k: v for k, v in hd.items() if k != head[2]}
        doc["note"] += f"; the header's {head[2]} (records + {head[1]}) is written by pack"
    if tail == "keep2":
        doc["tail"] = end.hex()
    doc["records"] = [room_unpack(fields, r, 0)[0] for r in recs]
    return json_rows(doc, ("records",))


def json_to_room(text):
    import json
    doc = json.loads(text)
    n, fields, tail, head = ROOM_LAYOUTS[doc["kind"]]
    out = room_pack(head[0], {**doc["header"], head[2]: len(doc["records"]) + head[1]}) if head else b""
    for rec in doc["records"]:
        out += room_pack(fields, rec)
    if tail == "count":
        out += struct.pack(">I", len(doc["records"]))
    elif tail == "keep2":
        out += bytes.fromhex(doc["tail"])
    elif tail:
        out += bytes.fromhex(tail)
    return out


# The last raw files, each read by one place in the C.
SABUN_IDS = range(2351, 2362)   # gEnemyFiles' (Emd_load); read by sabun.cpp
INIT_TBL_ID = 0x1F94            # Init_tbl_load (title.cpp), ending_load_init_tbl
DEMO_IDS = range(0x1F95, 0x1F9B)  # gTitleDemoFiles (Title_main_select, title.cpp)

# One entry of the init table: a saved game, G from Card_head to its end (game.h's Global)
INIT_FIELDS = (("Card_head", "512s"), ("Game_play_time", "i"), ("Front_play_time", "i"), ("Max_item_num", "B"),
               ("Stereo", "B"), ("Pl_id", "B"), ("Save_area", "B"), ("Vol_Se", "B"), ("Vol_Bgm", "B"), ("Key_idx", "B"),
               ("Pl_poison_down", "B"), ("Pl_poison_timer", "H"), ("Dummy16", "H"), ("Status_bak", "i"),
               ("Equip_id", "B"), ("Equip_no", "B"), ("Pl_life", "H"), ("Zonbi_cnt", "H"), ("Cure_cnt", "H"),
               ("Save_cnt", "H"), ("Pl_pos", "3h"), ("Weapon_mugen", "i"), ("Bgm_tbl", "142H"), ("F_atari", "h"),
               ("U_atari", "h"), ("Use_id", "h"), ("Get_id", "h"), ("Sce_work", "8h"), ("DSce_work", "4h"),
               ("Sce_tmp_work", "8h"), ("Stage_no", "h"), ("Room_no", "h"), ("Cut_no", "h"), ("Room_no_old", "h"),
               ("Cut_no_old", "h"), ("Sce_random", "H"), ("Player_life", "H"), ("Sce_timer", "h"),
               ("Change_player", "h"), ("Def_em_set", "h"), ("Def_aot_set", "h"), ("Count_down_timer", "H"),
               ("Scenario_flg", "8I"), ("Common_flg", "8I"), ("Room_flg", "2I"), ("Enemy_flg", "8I"),
               ("Enemy_flg2", "8I"), ("Item_flg", "8I"), ("Item_flg2", "4I"), ("Item_c_flg", "7I"), ("Map_o_flg", "I"),
               ("Map_flg", "5I"), ("Map_c_flg", "I"), ("Map_i_flg", "I"), ("Pri_be_flg", "64I"), ("File_flg", "I"),
               ("Zapping_flg", "2I"), ("Key_flg", "2I"), ("Item_work", "44B"), ("Item_boxwork", "256B"),
               ("File_tag_bk", "24B"), ("saved_cdir_y", "H"), ("clear_count", "B"), ("partner_flags", "B"),
               ("partner_life", "h"), ("options", "B"), ("file_list3", "8B"), ("file_list3_count", "B"))
INIT_ITEMS = ("Item_work", "Item_boxwork")  # ITEM_WORK records: Id, Num, Size, dummy

# A demo recording's head: GameLoopState from demo_stage to demo_input (main.h)
DEMO_FIELDS = (("stage", "B"), ("room", "B"), ("cut", "B"), ("equip_id", "B"), ("equip_no", "B"), ("key_idx", "B"),
               ("pl_id", "B"), ("pad4F", "B"), ("items", "44B"), ("frames", "H"), ("pos", "3h"), ("cdir_y", "H"))


def fields_doc(fields, data, at, items):
    """room_unpack's values as a file shows them: ITEM_WORK records by fours, flag words in hex, bytes as hex text."""
    out, at = room_unpack(fields, data, at)
    for name, f in fields:
        v = out[name]
        if name in items:
            out[name] = [v[i:i + 4] for i in range(0, len(v), 4)]
        elif f.endswith("s"):
            out[name] = v.rstrip(b"\0").hex()
        elif f.endswith("I"):
            out[name] = f"0x{v:08X}" if isinstance(v, int) else [f"0x{x:08X}" for x in v]
    return out, at


def fields_bytes(fields, doc, items):
    """fields_doc's reverse."""
    vals = {}
    for name, f in fields:
        v = doc[name]
        if name in items:
            v = [x for rec in v for x in rec]
        elif f.endswith("s"):
            v = bytes.fromhex(v)
        elif f.endswith("I"):
            v = int(v, 16) if isinstance(v, str) else [int(x, 16) for x in v]
        vals[name] = v
    return room_pack(fields, vals)


def sabun_to_json(data):
    """The vertices an enemy's parts blend between, as JSON; None when the file is not laid out so.

    The head is the mask of the parts that have a pose, where the frames start and one frame's size. A pose
    follows for each part of the mask: where its positions start, the bytes of one set, and its keys (the frame
    a key reads and its starting weight; Sa_dat_set swaps the two halves). A frame is every part's offset, x, y, z.
    A pose's positions are its rest set, then one set per key: x, y, z for each group of the mesh's shared vertices.
    """
    if len(data) < 24:
        return None
    mask, frames_ofs, frame_size = struct.unpack_from(">Iii", data)
    at, poses = 12, []
    for part in range(32):
        if mask >> part & 1:
            if at + 12 > len(data):
                return None
            pos, size, keys = struct.unpack_from(">iIi", data, at)
            if not 0 < keys < 256 or not size or pos + size * (keys + 1) > len(data):
                return None
            poses.append((part, pos, size, [list(struct.unpack_from(">HH", data, at + 12 + 4 * k)) for k in range(keys)]))
            at += 12 + 4 * keys
    if not poses or at != frames_ofs or frame_size < 6 or (poses[0][1] - frames_ofs) % frame_size:
        return None
    vecs = lambda at, size: ([list(struct.unpack_from(">3h", data, at + i)) for i in range(0, size - 5, 6)],
                             data[at + size - size % 6:at + size].hex())
    frames = [vecs(a, frame_size) for a in range(frames_ofs, poses[0][1], frame_size)]
    doc = {"format": "RE2 SABUN data (sabun.cpp): the vertices an enemy's parts blend between; tail: the bytes after a "
                     "list's last x, y, z",
           "frame_size": frame_size, "frames": [{"offsets": v, "tail": t} for v, t in frames],
           "poses": []}
    for part, pos, size, keys in poses:
        sets = [vecs(pos + size * k, size) for k in range(len(keys) + 1)]
        doc["poses"].append({"part": part, "key_bytes": size,
                             "keys": [{"frame": f, "weight": w} for f, w in keys],
                             "positions": [{"xyz": v, "tail": t} for v, t in sets]})
    return json_rows(doc, ("frames", "poses"))


def json_to_sabun(text):
    import json
    doc = json.loads(text)
    vecs = lambda rows, tail: b"".join(struct.pack(">3h", *v) for v in rows) + bytes.fromhex(tail)

    def together(sets, size, what):
        """the sets one after another; the game steps through them by one size."""
        if any(len(s) != size for s in sets):
            raise ValueError(f"{what} have to be {size} bytes each: change the size with them, and all of them alike")
        return b"".join(sets)

    parts = [p["part"] for p in doc["poses"]]
    if parts != sorted(set(parts) & set(range(32))):
        raise ValueError(f"the poses are for parts {parts}: the numbers have to rise, 0 to 31, each once")
    frames = together([vecs(f["offsets"], f["tail"]) for f in doc["frames"]], doc["frame_size"], "the frames")
    frames_ofs = 12 + sum(12 + 4 * len(p["keys"]) for p in doc["poses"])
    pos = frames_ofs + len(frames)
    head = struct.pack(">Iii", sum(1 << p["part"] for p in doc["poses"]), frames_ofs, doc["frame_size"])
    body = b""
    for p in doc["poses"]:
        if len(p["positions"]) != len(p["keys"]) + 1:
            raise ValueError(f"part {p['part']}: it needs its rest positions and one set a key")
        head += struct.pack(">iIi", pos + len(body), p["key_bytes"], len(p["keys"]))
        head += b"".join(struct.pack(">HH", k["frame"], k["weight"]) for k in p["keys"])
        body += together([vecs(s["xyz"], s["tail"]) for s in p["positions"]], p["key_bytes"], f"part {p['part']}'s positions")
    return head + frames + body


def inittbl_to_json(data):
    """The init table as JSON: the saved game each scenario starts from."""
    size = sum(struct.calcsize(">" + f) for _, f in INIT_FIELDS)
    if len(data) % size:
        return None
    doc = {"format": "RE2 init table: the game each G.scenario starts from, G from Card_head to its end "
                     "(Init_tbl_load); items are ITEM_WORK's Id, Num, Size, dummy",
           "entries": [fields_doc(INIT_FIELDS, data, at, INIT_ITEMS)[0] for at in range(0, len(data), size)]}
    return json_fields(doc, "entries")


def json_to_inittbl(text):
    import json
    return b"".join(fields_bytes(INIT_FIELDS, e, INIT_ITEMS) for e in json.loads(text)["entries"])


def demo_to_json(data):
    """A demo recording as JSON: where the player starts and what is held, then the pad, as [bits, frames] runs."""
    head, at = fields_doc(DEMO_FIELDS, data, 0, ("items",))
    pad = struct.unpack_from(f">{(len(data) - at) // 2}H", data, at)
    runs = []
    for v in pad:
        if runs and runs[-1][0] == v:
            runs[-1][1] += 1
        else:
            runs.append([v, 1])
    doc = {"format": "RE2 demo recording (PDEM_DAT, Title_main_select): the start, then the pad's bits a frame as "
                     "[bits, frames] (pad.cpp puts them in G.Padd: 0x1000 up, 0x2000 right, 0x4000 down, 0x8000 left); "
                     "frames past the count are left over from recording",
           "start": [head], "pad": [[f"0x{v:04X}", n] for v, n in runs]}
    return json_fields(doc, "start")


def json_to_demo(text):
    import json
    doc = json.loads(text)
    frames = sum(n for _, n in doc["pad"])
    if frames != 900:
        raise ValueError(f"the pad's runs add up to {frames} frames; the recording has 900 (demo_input, main.h)")
    return fields_bytes(DEMO_FIELDS, doc["start"][0], ("items",)) + b"".join(
        struct.pack(">H", int(v, 16)) * n for v, n in doc["pad"])


def json_fields(doc, key):
    """DOC as JSON, its KEY's records one field a line."""
    import json
    out = ["{"]
    for i, (k, v) in enumerate(doc.items()):
        end = "," if i + 1 < len(doc) else ""
        if k != key:
            out.append(f" {json.dumps(k)}: {json.dumps(v)}{end}")
            continue
        out.append(f" {json.dumps(k)}: [")
        for j, rec in enumerate(v):
            rows = [f"   {json.dumps(n)}: {json.dumps(x)}" for n, x in rec.items()]
            out += ["  {", ",\n".join(rows), "  }" + ("," if j + 1 < len(v) else "")]
        out.append(f" ]{end}")
    return "\n".join(out + ["}"]) + "\n"


# kind: (the ids, to JSON, from JSON)
LAST_KINDS = {"sabun": (SABUN_IDS, sabun_to_json, json_to_sabun),
              "inittbl": ((INIT_TBL_ID,), inittbl_to_json, json_to_inittbl),
              "demo": (DEMO_IDS, demo_to_json, json_to_demo)}


PACKING = {1: "stored", 0x10: "deflate", 2: "runs8", 4: "runs16"}  # a file's kind in its trailer: the manifest's word for it


def asset_extract(rom, outdir):
    """Each distinct asset file decoded into OUTDIR, and asset_manifest.tsv saying how to rebuild
    the cart bytes from it."""
    base, count, date, ents = asset_directory(rom)
    os.makedirs(outdir, exist_ok=True)
    byoff = {}
    for i, at, size, kind, _ in ents:
        byoff.setdefault((at, size, kind), []).append(i)
    rows = []
    byid = {e[0]: e for e in ents}
    get = lambda i: asset_decode(rom, *byid[i][1:4]) if i in byid else None
    screen = get(STATUS_SCREEN)
    sequences, composites, movements = anim_assets(rom, get)
    rooms = room_ids(rom)
    scripts = rooms["scdx"] | rooms["scd_leon"] | rooms["scd_claire"] | event_script_ids(rom)
    anim_lists = rooms["rbj_leon"] | rooms["rbj_claire"]
    pages = page_ids(rom) | UNLISTED_PAGES
    slot_ids = slot_table_ids(rom)
    esp_set = esp_ids(rom)
    scrolls = scroll_images(rom)
    for (at, size, kind), ids in sorted(byoff.items()):
        data = asset_decode(rom, at, size, kind)
        if store(data, kind) != rom[at:at + size]:
            sys.exit(f"extract: file {ids[0]}: packed again it is not the cartridge's")
        pad = rom[at + size] if size & 1 else ""  # what the packer's buffer still held
        row = f"{','.join(map(str, ids))}\t%s\t{PACKING[kind]}\t{pad}"
        m = next((n for sig, n in MAGICS if data.startswith(sig)), "bin")
        body = data
        if SND_SAMPLES in ids and samples_to_folder(data, get(SND_SMPDIR), os.path.join(outdir, f"{ids[0]:04d}.samples")):
            rows.append(row % f"{ids[0]:04d}.samples")  # the folder gives the bytes back (checked), so no .bin
            continue
        if GSM_STREAMS in ids and voices_to_folder(data, os.path.join(outdir, f"{ids[0]:04d}.voices")):
            rows.append(row % f"{ids[0]:04d}.voices")  # the folder gives the bytes back (checked), so no .bin
            continue
        if texture_dims(data):
            png = texture_to_png(data)
            if png_to_asset(png) == data:  # the PNG gives the bytes back, or it stays .bin
                m, body = "texture", png
        mj = mask_to_json(data) if m == "bin" else None
        if mj and json_to_mask(mj) == data:  # the JSON gives the bytes back, or it stays .bin
            m, body = "mask", mj.encode()
        if m == "bin" and tim_dims(data):
            png = tim_to_png(data)
            if png_to_asset(png) == data:  # the PNG gives the bytes back, or it stays .bin
                m, body = "tim", png
        if m == "bin" and data and len(data) % 1200 == 0 and \
                any(i in ITEM_ICONS or i == MIX_ICONS for i in ids):  # 40x30, one or stacked
            png = icon_to_png(data, icon_palette(screen))
            if png_to_asset(png) == data:
                m, body = "icon", png
        if m == "bin" and mesh_items(data) is not None:
            gl = mesh_to_gltf(data)
            if gltf_to_mesh(gl) == data:  # the glTF gives the bytes back, or it stays .bin
                m, body = "mesh", gl.encode()
        own = lambda table: next((table[i] for i in ids if i in table), None)
        if m == "bin" and own(sequences):  # each JSON gives the bytes back, or the file stays .bin
            cj = clip_to_json(data, set().union(*(sequences.get(i, ()) for i in ids)))
            if json_to_clip(cj) == data:
                m, body = "clips", cj.encode()
        if m == "bin" and own(composites):
            cj = composite_to_json(data, get)
            if json_to_composite(cj) == data:
                m, body = "composite", cj.encode()
        if m == "bin" and own(movements):
            mj = movement_to_json(data, *own(movements))
            if mj and json_to_movement(mj) == data:
                m, body = "movement", mj.encode()
        if m == "bin" and any(i in scripts for i in ids) and script_functions(data) is not None:
            sj = script_to_json(data)
            if json_to_script(sj) == data:
                m, body = "script", sj.encode()
        for rk in ROOM_LAYOUTS:  # the JSON gives the bytes back, or the file stays .bin
            if m == "bin" and any(i in rooms[rk] for i in ids) and room_records(data, rk):
                rj = room_to_json(data, rk)
                if json_to_room(rj) == data:
                    m, body = rk, rj.encode()
        if m == "bin" and any(i in rooms["msg"] for i in ids) and msg_split(data):
            mj = msg_to_json(data)
            if json_to_msg(mj) == data:
                m, body = "msg", mj.encode("utf-8")
        if m == "bin" and any(i in rooms["edt"] for i in ids) and edt_to_json(data):
            ej = edt_to_json(data)
            if json_to_edt(ej) == data:
                m, body = "edt", ej.encode()
        if m == "bin" and any(i in slot_ids for i in ids) and edt_to_json(data):
            ej = edt_to_json(data)
            if json_to_edt(ej) == data:
                m, body = "slots", ej.encode()
        if m == "bin" and any(i in anim_lists for i in ids) and anim_list(data):
            aj = anim_list_to_json(data)
            if json_to_anim_list(aj) == data:
                m, body = "animlist", aj.encode()
        if m == "bin" and SND_SMPDIR in ids and sampledir_to_json(data):
            sj = sampledir_to_json(data)
            if json_to_sampledir(sj) == data:
                m, body = "sampledir", sj.encode()
        if m == "bin" and any(i in OPTIONS_PICTURES for i in ids) and len(data) == 320 * 240 * 2:
            png = fb_to_png(data)
            if png_to_asset(png) == data:  # the PNG gives the bytes back, or it stays .bin
                m, body = "fb", png
        sc = next((scrolls[i] for i in ids if i in scrolls), None)
        if m == "bin" and sc and len(data) == sc[0] * SCROLL_ROW.get(sc[1], -1):
            png = scroll_to_png(data, sc[1])
            if png_to_asset(png) == data:  # the PNG gives the bytes back, or it stays .bin
                m, body = "scroll", png
        if m == "bin" and ID_KIND in ids and idkind_to_json(data):
            kj = idkind_to_json(data)
            if json_to_idkind(kj) == data:
                m, body = "idkind", kj.encode()
        if m == "bin" and SND_PROJ in ids and sndproj_to_json(data):
            sj = sndproj_to_json(data)
            if json_to_sndproj(sj) == data:
                m, body = "sndproj", sj.encode()
        if m == "bin" and SND_POOL in ids and sndpool_to_json(data):
            sj = sndpool_to_json(data)
            if json_to_sndpool(sj) == data:
                m, body = "sndpool", sj.encode()
        if m == "bin" and any(i in esp_set for i in ids) and esp_to_json(data):
            ej = esp_to_json(data)
            if json_to_esp(ej) == data:
                m, body = "esp", ej.encode()
        if m == "bin" and data[:4] == b"\0\0\0\x18":
            sj = song_to_json(data)
            if sj and json_to_song(sj) == data:  # the JSON gives the bytes back, or it stays .bin
                m, body = "song", sj.encode()
        for lk, (lids, to_json, from_json) in LAST_KINDS.items():
            if m == "bin" and any(i in lids for i in ids):
                lj = to_json(data)
                if lj and from_json(lj) == data:  # the JSON gives the bytes back, or it stays .bin
                    m, body = lk, lj.encode()
        if m == "bin" and any(i in pages for i in ids):  # stored as it is: the round trip is the identity
            m = "text"
        name = f"{ids[0]:04d}{EXT.get(m, '.bin')}"
        with open(os.path.join(outdir, name), "wb") as f:
            f.write(body)
        rows.append(row % name)
    with open(os.path.join(outdir, "ipl3.bin"), "wb") as f:  # Nintendo's boot code
        f.write(rom[0x40:0x1000])
    with open(os.path.join(outdir, "asset_manifest.tsv"), "w", newline="\n") as f:
        f.write(f"# RE2 asset directory: {count} slots, date {date!r}\n# ids\tfile\tpacking\tpad\n")
        f.write("\n".join(rows) + "\n")
    print(f"extract: {len(rows)} files to {outdir}, each packed again to the cartridge's bytes")
    return 0


def asset_pack(rom, adir):
    """The asset region rebuilt from ADIR alone, compared with the ROM."""
    base = asset_directory(rom)[0]
    out, n = asset_region(adir)
    print(f"pack: {n} files from {adir}: {len(out):,} bytes, differing from the ROM: "
          f"{sum(1 for a, b in zip(out, rom[base:]) if a != b)}")
    return 0 if out == rom[base:base + len(out)] else 1


def asset_header(line):
    """The asset directory's first 0x28 bytes, from the manifest's first line: how many slots, and when the game's tool made it,
    as C's ctime writes that."""
    count, date = re.search(r"(\d+) slots, date '([^']*)'", line).groups()
    return struct.pack(">II", int(count), 0) + (date + "\n").encode("ascii").ljust(31, b"\0") + b"\n"


def file_data(adir, name):
    """A file's bytes, unpacked, from what extract made of it: the format its name says, back to the game's."""
    path = os.path.join(adir, name)
    if name.endswith(".samples"):
        return folder_to_samples(path)
    if name.endswith(".voices"):
        return folder_to_voices(path)
    with open(path, "rb") as f:
        data = f.read()
    ext = name.split(".", 1)[1]
    if ext == "png":
        return png_to_asset(data)
    if ext == "gltf":
        return gltf_to_mesh(data.decode())
    if not ext.endswith(".json"):
        return data
    kind = ext[:-5]
    back = {"mask": json_to_mask, "clips": json_to_clip, "composite": json_to_composite, "movement": json_to_movement,
            "script": json_to_script, "msg": json_to_msg, "edt": json_to_edt, "slots": json_to_edt, "song": json_to_song,
            "sampledir": json_to_sampledir, "idkind": json_to_idkind, "sndproj": json_to_sndproj, "sndpool": json_to_sndpool,
            "esp": json_to_esp, "animlist": json_to_anim_list, **{k: json_to_room for k in ROOM_LAYOUTS},
            **{k: from_json for k, (_, _, from_json) in LAST_KINDS.items()}}
    return back[kind](data.decode("utf-8"))


def asset_region(adir):
    """(the asset region's bytes made from ADIR, how many files): the directory, then each file, its filler byte when its size is
    odd, and a trailer (its packing, its unpacked size)."""
    with open(os.path.join(adir, "asset_manifest.tsv")) as f:
        header = asset_header(f.readline())
        lines = [ln.rstrip("\n").split("\t") for ln in f if not ln.startswith("#")]
    count = struct.unpack_from(">I", header)[0]
    slots, files, at = [(0xFFFFFFFF, 0)] * count, [], len(header) + 8 * count
    for ids, name, packing, pad in lines:
        try:
            data = file_data(adir, name)
        except (ValueError, LookupError, TypeError, struct.error, zlib.error) as e:
            sys.exit(f"{os.path.join(adir, name)} cannot go back into the game: {type(e).__name__}: {e}")
        kind = next(k for k, p in PACKING.items() if p == packing)
        if kind == 4 and len(data) % 2:
            kind = 2  # an edited text with an odd length: runs of halfwords would lose its last byte, runs of bytes do not
        stored = store(data, kind)
        for i in ids.split(","):
            slots[int(i)] = at, len(stored)
        filler = bytes([int(pad or 0)]) if len(stored) & 1 else b""
        files.append(stored + filler + struct.pack(">II", kind << 16, len(data)))
        at += len(files[-1])
    return header + b"".join(struct.pack(">II", *s) for s in slots) + b"".join(files), len(files)


def second_slot_patch(first, second):
    """The cartridge's record of an enemy overlay's second slot: for each byte that is not the same in the two links, how
    far it is from the last one (u16), the byte, and a zero."""
    out, last = bytearray(), 0
    for k, (a, b) in enumerate(zip(first, second)):
        if a != b:
            out += struct.pack(">HBx", k - last, b)
            last = k
    return bytes(out)


def header_checksum(rom):
    """The header's two checksum words, from the megabyte after Nintendo's boot code, worked out as that code does (ROM
    0x5A0-0x660)."""
    mask = 0xFFFFFFFF
    total = carries = xors = turned_total = mixed = crossed = 0x3F * 0x5D588B65 + 1 & mask
    for word in struct.unpack(">262144I", rom[0x1000:0x101000]):
        total += word
        carries += total >> 32
        total &= mask
        xors ^= word
        turned = (word << (word & 31) | word >> 32 - (word & 31)) & mask
        turned_total = turned_total + turned & mask
        mixed ^= total ^ word if mixed < word else turned
        crossed += word ^ turned_total
    return (total ^ carries ^ xors) & mask, (turned_total ^ mixed ^ crossed) & mask


ROM_SIZE = 0x4000000
ENEMIES = range(11, 39)  # the enemy overlays; the table's next 28 records are their patches for the second slot


def make_rom(adir):
    """(the ROM, [(what, bytes)]) from our own files only: src/rom_header.s, Nintendo's boot code from ADIR, `canon.py build`'s
    two links, and the assets in ADIR."""
    import canon
    head = os.path.join(ROOT, "build", "rom_header.bin")
    rc, _, err = canon.run([canon.OBJCOPY, "-O", "binary", "-j", ".data", os.path.join(ROOT, "build", "src", "rom_header.o"), head])
    if rc:
        sys.exit("romcheck: " + err)
    parts = [os.path.join(adir, "ipl3.bin"), *(os.path.join(ROOT, "build", n) for n in ("code.bin", "code_slot2.bin"))]
    header, ipl3, code, moved = (open(q, "rb").read() for q in (head, *parts))
    rc, syms, err = canon.run([canon.NM, os.path.join(ROOT, "build", "re2.elf")])
    sym = {n: int(v, 16) & 0xFFFFFFFF for v, n in re.findall(r"^([0-9a-f]+) \w (\w+_(?:ROM_START|ROM_END|VRAM))$", syms, re.M)}
    boot = bytearray(code[:sym["boot_ROM_END"]])
    table, cart, packed, images = boot.index(MAGIC), len(header) + len(ipl3) + len(boot), [], {}
    tally = [("header", len(header)), ("Nintendo's boot code (extracted)", len(ipl3)), ("boot, not packed", len(boot))]
    for i in range(1, ASSET_SLOT):  # as the game's own tool did: pack, then fill in the table from the link
        rec, ovl, blob = table + 16 * i, f"ovl{i:03d}", b""
        load, end = struct.unpack_from(">II", boot, rec + 8)
        if i > ENEMIES[-1]:
            first, second = images[i - len(ENEMIES)]
            blob, end = second_slot_patch(first, second), load + len(first)
        elif ovl + "_ROM_START" in sym:
            part = slice(sym[ovl + "_ROM_START"], sym[ovl + "_ROM_END"])
            images[i] = code[part], moved[part]
            blob, load = zlib_pack(code[part]), sym[ovl + "_VRAM"]
            end = load + len(code[part])
        struct.pack_into(">IIII", boot, rec, 0xB0000000 | cart, len(blob), load, end)
        packed.append(blob + bytes(len(blob) & 1))
        cart += len(packed[-1])
    struct.pack_into(">I", boot, table + 16 * ASSET_SLOT, 0xB0000000 | cart)
    assets, n = asset_region(adir)
    last = len(ENEMIES)
    tally += [("overlays, deflated", sum(map(len, packed[:-last]))), ("enemies' second-slot patches", sum(map(len, packed[-last:]))),
              (f"assets, {n} files", len(assets))]
    rom = bytearray(header + ipl3 + boot + b"".join(packed) + assets)
    if len(rom) > ROM_SIZE:
        sys.exit(f"romcheck: the changed files make the cartridge {len(rom) - ROM_SIZE:,} bytes too long; it holds {ROM_SIZE:,}")
    tally.append(("zeros to the end", ROM_SIZE - len(rom)))
    rom += bytes(ROM_SIZE - len(rom))
    struct.pack_into(">II", rom, 0x10, *header_checksum(rom))
    return bytes(rom), tally


def rom_check(adir):
    """build/re2.us.z64, made from our own files, against re2.us.sha1 and the cartridge."""
    import hashlib
    rom, tally = make_rom(adir)
    with open(os.path.join(ROOT, "build", "re2.us.z64"), "wb") as f:
        f.write(rom)
    for what, n in tally:
        print(f"  {what:<34} {n:>11,} bytes")
    with open(os.path.join(ROOT, "re2.us.sha1")) as f:
        want = f.read().split()[0]
    got, cart = hashlib.sha1(rom).hexdigest(), read_rom()
    bad = 0 if rom == cart else sum(1 for a, b in zip(rom, cart) if a != b) + abs(len(rom) - len(cart))
    print(f"romcheck: build/re2.us.z64, {len(rom):,} bytes, differing from the ROM: {bad}; sha1 {got} "
          f"{'MATCHES' if got == want else 'DIFFERS from ' + want}")
    return 0 if got == want and not bad else 1


MAGICS = [(b"\xff\xd8\xff", "jfif"), (b"\x00\x00\x01\xb3", "mpeg"), (b"RIFF", "riff"),
          (b"\x00\x00\x01\xba", "mpeg-ps")]


def pieces(rom):
    """Every code-bearing piece: (name, rom offset, stored size, vram, bytes, full size)."""
    out = [("boot", 0x1000, BOOT_END - 0x1000, BOOT_VRAM, rom[0x1000:BOOT_END], BOOT_END - 0x1000)]
    for i, off, size, load, end in overlays(rom):
        if size == 0 or end <= load:
            continue
        data = unzip(rom, off, size)
        if data is None or len(data) != end - load:
            out.append((f"ovl{i:03d}?", off, size, load, b"", end - load))  # a patch for the second slot (apply_patch)
            continue
        out.append((f"ovl{i:03d}", off, size, load, data, len(data)))
    return out


def apply_patch(base, patch):
    """An overlay with a second-slot patch applied (Em_bin_load: a record is a halfword to go on by, the byte to put there, and
    one unused)."""
    out = bytearray(base)
    cur = 0
    for o in range(0, len(patch) - 3, 4):
        cur += struct.unpack_from(">H", patch, o)[0]
        out[cur] = patch[o + 2]
    return bytes(out)


def relocation_only(base, moved, delta):
    """(changed words, words that are NOT explained as a relocation by delta)."""
    changed = bad = 0
    for o in range(0, len(base) - 3, 4):
        x, y = struct.unpack_from(">I", base, o)[0], struct.unpack_from(">I", moved, o)[0]
        if x == y:
            continue
        changed += 1
        if x >> 26 in (2, 3) and y >> 26 == x >> 26:  # j / jal: the target moved
            ok = ((y & 0x3FFFFFF) - (x & 0x3FFFFFF)) * 4 == delta
        elif x >> 26 == 15 and x >> 16 == y >> 16:  # lui: the high half (plus a carry from the low)
            ok = ((y & 0xFFFF) - (x & 0xFFFF)) & 0xFFFF in ((delta >> 16) & 0xFFFF, ((delta >> 16) + 1) & 0xFFFF)
        elif x >> 16 == y >> 16:  # the low 16 bits (an addiu/ori/load/store lo half)
            ok = ((y & 0xFFFF) - (x & 0xFFFF)) % 0x10000 == delta % 0x10000
        else:  # a data word holding an address
            ok = (y - x) & 0xFFFFFFFF == delta & 0xFFFFFFFF
        bad += not ok
    return changed, bad


def second_slot(rom):
    """[(patch record, its overlay, changed words, unexplained words)] for each patch: an enemy overlay moved to the second
    slot (Em_bin_load, em_set.cpp)."""
    records = overlays(rom)
    bases = {}
    for i, off, size, load, end in records:
        data = unzip(rom, off, size)
        if data is not None and len(data) == end - load:
            bases.setdefault(len(data), []).append((i, load, data))
    out = []
    for i, off, size, load, end in records:
        if size == 0 or unzip(rom, off, size) is not None:
            continue
        cands = bases.get(end - load, [])
        if len(cands) != 1:
            out.append((i, None, 0, 0))
            continue
        b, bload, bdata = cands[0]
        moved = apply_patch(bdata, rom[off:off + size])
        changed, bad = relocation_only(bdata, moved, load - bload)
        out.append((i, b, changed, bad))
    return out


def measure(data):
    """(code words in runs of 16+ valid instructions, jr $ra count, sp-prologue count)."""
    import rabbitizer
    words = [struct.unpack_from(">I", data, o)[0] for o in range(0, len(data) - 3, 4)]
    code = run = 0
    jr = pro = 0
    for w in words:
        ins = rabbitizer.Instruction(w)
        ok = w != 0 and ins.isValid()
        if ok:
            run += 1
            name = ins.getOpcodeName()
            if name == "jr" and (w >> 21) & 31 == 31:
                jr += 1
            if name == "addiu" and (w >> 21) & 31 == 29 and (w >> 16) & 31 == 29 and (w & 0x8000):
                pro += 1
        else:
            if run >= 16:
                code += run
            run = 0
    if run >= 16:
        code += run
    return 4 * code, jr, pro


def text_bounds(data):
    """(start, end) of a piece's CPU text: the first run of 16+ valid instructions that holds a
    `jr $ra` and an `addiu $sp, $sp, -n` (RSP microcode has neither a CPU stack nor COP2-free
    runs), to the delay slot of the last `jr $ra`, 16-aligned."""
    import rabbitizer
    words = [struct.unpack_from(">I", data, o)[0] for o in range(0, len(data) - 3, 4)]

    def cpu(w):
        # COP2, lwc2 and swc2 are the RSP's vector unit: the VR4300's code never uses them
        return w != 0 and w >> 26 not in (0x12, 0x32, 0x3A) and rabbitizer.Instruction(w).isValid()

    start = None
    i = 0
    while i < len(words) and start is None:
        if not cpu(words[i]):
            i += 1
            continue
        j = i
        while j < len(words) and (cpu(words[j]) or words[j] == 0):
            j += 1
        if j - i >= 16 and 0x03E00008 in words[i:j] and any(w >> 16 == 0x27BD and w & 0x8000
                                                            for w in words[i:j]):
            start = (4 * i + 15) & ~15  # a file starts 16-aligned
        i = j
    last = max(o for o, w in enumerate(words) if w == 0x03E00008)
    end = 4 * (last + 2)
    while end % 16 and end < len(data) and words[end // 4] == 0:
        end += 4
    return start, end


def ucode_tail(data, s, e):
    """The offset where RSP microcode starts after the CPU text in data[s:e], or None: a 16-aligned
    offset after a zero word, from which a COP2/lwc2/swc2 word comes before any `jr $ra`, and with
    no stack frame (addiu $sp, $sp, -n) and no jal from there to e."""
    words = [struct.unpack_from(">I", data, o)[0] for o in range(0, e - 3, 4)]
    rsp = lambda w: w >> 26 in (0x12, 0x32, 0x3A)
    frame = lambda w: w >> 16 == 0x27BD and w & 0x8000
    jal = lambda w: w >> 26 == 0x03
    cpu_tail = len(words)  # past the last CPU-only sign, nothing can be microcode before it
    for i in range(len(words) - 1, -1, -1):
        if frame(words[i]) or jal(words[i]):
            cpu_tail = i + 1
            break
    for b in range(((max(s, 4 * cpu_tail) + 15) & ~15) // 4, len(words), 4):
        if words[b - 1] != 0:
            continue
        for w in words[b:]:
            if w == 0x03E00008:
                break
            if rsp(w):
                return 4 * b
    return None


IDA_DIR = os.path.join(os.path.dirname(ROOT), "ida", "re2")


def extend_text(data, end, limit=0x2000):
    """IDA's text end, pushed past functions nothing calls (IDA leaves them undecoded): while the
    words after it are valid CPU instructions up to a `jr $ra` and its delay slot, they are text."""
    import rabbitizer
    while True:
        o = end
        while o + 8 <= len(data) and o - end < limit:
            w = struct.unpack_from(">I", data, o)[0]
            if w >> 26 in (0x12, 0x32, 0x3A) or (w and not rabbitizer.Instruction(w).isValid()):
                return end
            if w == 0x03E00008:
                end = o + 8
                break
            o += 4
        else:
            return end


def ida_text(name, vram, size):
    """(start, end, extras) as offsets in the piece, from IDA's export, or None without one.
    start/end: the main text, IDA's functions merged across gaps under 16 KB, the largest one.
    extras: [(start, end, ida name)] of IDA functions outside it that the main text calls."""
    import json
    path = os.path.join(IDA_DIR, f"{name}_{vram:08X}.json")
    if not os.path.exists(path):
        return None
    with open(path) as f:
        d = json.load(f)
    merged = []
    for a, b in sorted((fn["start"], fn["end"]) for fn in d["functions"] if fn["start"] is not None):
        if merged and a - merged[-1][1] < 0x4000:
            merged[-1][1] = max(merged[-1][1], b)
        else:
            merged.append([a, b])
    a, b = max(merged, key=lambda m: m[1] - m[0])
    called = set()
    for fn in d["functions"]:
        if fn["start"] is not None and a <= fn["start"] < b:
            for ins in fn["ins"]:
                if ins[2] == "jal":
                    m = re.search(r"([0-9A-F]{8})", ins[3])
                    if m:
                        called.add(int(m.group(1), 16))
    extras = sorted((fn["start"] - vram, fn["end"] - vram, fn["name"]) for fn in d["functions"]
                    if fn["start"] is not None and not a <= fn["start"] < b and fn["start"] in called)
    return a - vram, b - vram, extras


def ida_functions(name, vram, s, e, data):
    """[(address, size)] of IDA's functions inside [s, e) of a piece (offsets), from its export,
    with switch cases joined to their switch: a function that ends a block in a computed jump
    (`jr` on a register other than $ra) and references a table of addresses inside the text owns
    every function that table points into (IDA, like spimdisasm, starts a new function after each
    case's own `jr $ra`)."""
    import json
    path = os.path.join(IDA_DIR, f"{name}_{vram:08X}.json")
    if not os.path.exists(path):
        return []
    with open(path) as f:
        d = json.load(f)
    lo, hi = vram + s, vram + e
    fns = sorted(([fn["start"], fn["end"], fn["ins"]] for fn in d["functions"]
                  if fn["start"] is not None and lo <= fn["start"] < hi and fn["end"] <= hi),
                 key=lambda x: x[0])
    ends = {}
    for start, end, ins in fns:
        if not any(i[2] == "jr" and "$ra" not in i[3] for i in ins):
            continue
        # a GCC switch bounds its index first (`sltiu $x, $y, N`): the table has N entries; the
        # next switch's table can follow it directly
        counts = [int(m.group(1), 0) for i in ins if i[2] == "sltiu"  # IDA: 0x1A or 8
                  for m in [re.search(r"\b(0x[0-9A-Fa-f]+|[0-9]+)$", i[3])] if m]
        if not counts:
            continue
        last = end
        for i in ins:
            t = i[4]
            if t is None or not (vram <= t < vram + len(data)) or lo <= t < hi or t % 4:
                continue
            o = t - vram
            while o + 4 <= min(len(data), t - vram + 4 * max(counts)):  # the table's entries
                w = struct.unpack_from(">I", data, o)[0]
                if not (start <= w < hi):
                    break
                last = max(last, w)
                o += 4
        if last > end:
            ends[start] = last
    for a in sorted(FUNCTION_STARTS):  # functions IDA has none for: their start, before the merges
        if lo <= a < hi and all(f[0] != a for f in fns):
            fns.append([a, a, []])  # no instructions from IDA (no switch to join)
            fns.sort(key=lambda f: f[0])
            k = next(j for j, f in enumerate(fns) if f[0] == a)  # it runs to the next function
            end = fns[k + 1][0] if k + 1 < len(fns) else hi      # (less the zero words that end
            while (end - 4 > a and struct.unpack_from(">I", data, end - 4 - vram)[0] == 0
                   and struct.unpack_from(">I", data, end - 8 - vram)[0] != 0x03E00008):
                end -= 4                     # a file; the nop in jr $ra's delay slot stays)
            fns[k][1] = end
    for k in range(len(fns) - 1, 0, -1):  # parts that are one function (MERGE_INTO_PREVIOUS)
        if fns[k][0] in MERGE_INTO_PREVIOUS:
            fns[k - 1][1] = max(fns[k - 1][1], fns[k][1])
            del fns[k]
    for k in range(len(fns)):  # a tail IDA has no function for (spimdisasm splits it on its own):
        if fns[k][1] in MERGE_INTO_PREVIOUS:  # the function ending there runs to the next one, less
            end = fns[k + 1][0] if k + 1 < len(fns) else hi  # the zero words that end a file (else
            while end - 4 > fns[k][1] and struct.unpack_from(">I", data, end - 4 - vram)[0] == 0:
                end -= 4                                      # epirawread's file boundary is lost)
            fns[k][1] = end
    out, i = [], 0
    while i < len(fns):
        start, end = fns[i][0], fns[i][1]
        reach = ends.get(start, 0)
        while i + 1 < len(fns) and fns[i + 1][0] <= reach:  # a case body: part of this switch
            i += 1
            end = max(end, fns[i][1])
            reach = max(reach, ends.get(fns[i][0], 0))
        if reach >= end:  # cases IDA has no function for: the switch runs to the next function
            end = fns[i + 1][0] if i + 1 < len(fns) else hi
        out.append((start, end - start))
        i += 1
    return out


def splat_config(rom):
    """(code.bin bytes, yaml text) for every piece with data."""
    blob = bytearray()
    segs = []
    slots = {}
    ucode = {}  # piece: where RSP microcode follows its CPU text (ucode_tail)
    for name, off, size, vram, data, full in pieces(rom):
        if not data:
            continue
        while len(blob) % 16:
            blob += b"\0"
        at = len(blob)
        blob += data
        it = ida_text(name, vram, len(data))
        if it:
            s, e, extras = it
            hs, _ = text_bounds(data)  # IDA misses an overlay's entry (called only by pointer)
            s = min(s, hs) if hs is not None else s
            e = extend_text(data, e)   # and functions after its last one that nothing calls
            e = (e + 15) & ~15 if all(b == 0 for b in data[e:(e + 15) & ~15]) else e
        else:
            (s, e), extras = text_bounds(data), []
        slots.setdefault(vram, []).append(name)
        ucode[name] = ucode_tail(data, s or 0, e)
        segs.append((name, at, vram, s, e, len(data), extras, bool(it)))
    out = ["name: Resident Evil 2 (North America)",
           "# baserom/code.bin is made by `canon.py rom` (re2_rom.py codebin alone): the boot segment",
           "# and every deflate overlay, decompressed, one after another. The ROM's sha1 is in",
           "# re2.us.sha1.",
           "options:",
           "  basename: re2",
           "  target_path: baserom/code.bin",
           "  elf_path: build/re2.elf",
           "  base_path: .",
           "  platform: n64",
           "  compiler: GCC",
           "  # Overlays share VRAM slots: names carry the segment so they cannot collide",
           "  symbol_name_format: $VRAM_$SEG",
           "  hasm_in_src_path: True",
           "  disassemble_all: True",
           "  ld_script_path: re2.ld",
           "  # Pieces mix text and data out of section order (ovl001: microcode, text, data, a",
           "  # cache routine, data): link in ROM order, and let splat's pieces keep their own",
           "  # padding (a file's 16-byte alignment is in the bytes before it)",
           "  ld_legacy_generation: True",
           "  subalign: 4",
           "  ld_align_section_vram_end: False",
           "  find_file_boundaries: True",
           "  o_as_suffix: True",
           "  use_legacy_include_asm: False",
           "  # include_asm.h, macro.inc and labels.inc are ours (tracked): splat must not rewrite them",
           "  generate_asm_macros_files: False",
           "  # numbered float registers ($f0): KMC's gas 2.6 (libultra's files) has no o32 names",
           "  mips_abi_float_regs: numeric",
           "  symbol_addrs_path:",
           "    - symbol_addrs.txt",
           "    - symbol_addrs_ida.txt",
           "  # ASCII only: a guessed non-ASCII string (C6 C6 at 0x800EAA58) is written to the .s as",
           "  # UTF-8 and assembles to other bytes",
           "  string_encoding: ASCII",
           "  data_string_encoding: ASCII",
           "  rodata_string_guesser_level: 2",
           "  data_string_guesser_level: 2",
           "segments:"]
    for name, at, vram, s, e, size, extras, _ in segs:
        out += [f"  - name: {name}",
                "    type: code",
                f"    start: 0x{at:X}",
                f"    vram: 0x{vram:08X}"]
        if name not in ("boot", "ovl001"):  # every overlay: 3 and 7 overlap the slots too
            out.append(f"    exclusive_ram_id: slot_{vram:08X}")
        out.append("    subsegments:")
        if s:
            out.append(f"      - [0x{at:X}, bin, {name}_head]")
        # split once any folder of the piece exists (its own, or a file's piece_ADDR: boot's first
        # file is hand asm in src/, so asm/*/boot is gone)
        if name in FILE_SPLIT and any(d == name or d.startswith(name + "_")
                                      for k in ("nonmatchings", "matchings")
                                      if os.path.isdir(os.path.join(ROOT, "asm", k))
                                      for d in os.listdir(os.path.join(ROOT, "asm", k))):
            files = file_split(name, vram, s, e, size)
            for k, (fname, tstart, _) in enumerate(files):  # the first file from the text start:
                off = s if k == 0 else tstart - vram          # boot's entry point is not a func_
                kind = ("bin" if tstart in UCODE_FILES.get(name, ()) else
                        "hasm" if tstart in HASM_FILES.get(name, ()) else "c")
                out.append(f"      - [0x{at + off:X}, {kind}, {fname}{'_ucode' if kind == 'bin' else ''}]")
            if ucode.get(name):
                out.append(f"      - [0x{at + ucode[name]:X}, bin, {name}_ucode]")
            for fname, _, rstart in files:
                if rstart is not None:
                    out.append(f"      - [0x{at + rstart - vram:X}, .rodata, {fname}]")
        else:
            out.append(f"      - [0x{at + s:X}, c, {name}]")
            if ucode.get(name):
                out.append(f"      - [0x{at + ucode[name]:X}, bin, {name}_ucode]")
            if e < size:  # the C file's own rodata: splat moves each function's constants into its .s
                out.append(f"      - [0x{at + e:X}, .rodata, {name}]")
        for xs, xe, xn in extras:  # a called function outside the main text: hand-written asm, in a
            sub = f"{name}_{vram + xs:08X}"  # segment of its own (legacy ld puts it in bss otherwise)
            out += [f"  - name: {sub}", "    type: code", f"    start: 0x{at + xs:X}",
                    f"    vram: 0x{vram + xs:08X}", "    subsegments:",
                    f"      - [0x{at + xs:X}, asm, {sub}]"]
            if xe < size:
                out.append(f"      - [0x{at + xe:X}, data, {name}_{vram + xe:08X}]")
    out.append(f"  - [0x{len(blob):X}]")
    return bytes(blob), "\n".join(out) + "\n", segs


def renames():
    """{func_ADDR_piece: real name} from renames.txt (`old new` lines); empty when there is no such file."""
    out = {}
    p = os.path.join(ROOT, "renames.txt")
    if os.path.exists(p):
        with open(p) as f:
            for ln in f:
                w = ln.split("#")[0].split()
                if len(w) == 2:
                    out[w[0]] = w[1]
    return out


def source_files(piece):
    """[(first function address, [function names], set of referenced data addresses)] for a piece,
    split where a function's .s has nop padding after its endlabel (a source file ends there)."""
    # every folder splat may have written the piece's functions to: nonmatchings/ and matchings/
    # (a function already in C), under the piece's name or a source file's (piece_ADDR)
    paths, real = {}, {new: old for old, new in renames().items()}
    for kind in ("nonmatchings", "matchings"):
        base = os.path.join(ROOT, "asm", kind)
        if not os.path.isdir(base):
            continue
        for d in os.listdir(base):
            if d == piece or d.startswith(piece + "_"):
                for n in os.listdir(os.path.join(base, d)):
                    # the same files as before names: func_ADDR_piece, or a real name from
                    # renames.txt (entrypoint and the other hand names stay out, as they were)
                    old = real.get(n[:-2], n[:-2])  # a renamed function's address is in its old name
                    if old.startswith("func_") and old.endswith(f"_{piece}"):
                        paths[n[:-2]] = (int(old[5:13], 16), os.path.join(base, d, n))
    funcs = sorted((a, n) for n, (a, p) in paths.items())
    paths = {n: p for n, (a, p) in paths.items()}
    # a renamed data name stands for its address (the rename must not move a file's rodata start)
    data_names = {new: int(m.group(1), 16) for new, old in real.items()
                  for m in [re.match(r"(?:D|jtbl)_([0-9A-F]{8})", old)] if m}
    named = re.compile(r"\b(" + "|".join(map(re.escape, data_names)) + r")\b") if data_names else None
    # a piece's file with no function .s (microcode as bin, hand asm kept in src/) is a file of
    # its own, and the function after it starts the next one
    if funcs:
        have = {a for a, _ in funcs}
        funcs = sorted(funcs + [(a, None) for a in UCODE_FILES.get(piece, set()) | HASM_FILES.get(piece, set())
                                if a not in have],
                       key=lambda t: t[0])
    files, cur = [], None
    for addr, name in funcs:
        if name is None:
            files.append([addr, [], set()])
            cur = None
            continue
        if cur is None or addr in FILE_STARTS:
            cur = [addr, [], set()]
            files.append(cur)
        with open(paths[name]) as f:
            text = f.read()
        cur[1].append(name)
        body = text.split("endlabel")[0]
        cur[2] |= {int(x, 16) for x in re.findall(r"\b(?:D|jtbl)_([0-9A-F]{8})", body)}
        if named:
            cur[2] |= {data_names[x] for x in named.findall(body)}
        tail = text.split("endlabel ", 1)
        if len(tail) == 2 and re.search(r"\*/\s+nop\b", tail[1]):
            cur = None
    return files


# Functions IDA (and so splat) split in two that are one: the second part's address. Of each,
# nothing calls the second part, and the first branches into it.
MERGE_INTO_PREVIOUS = {
    0x800A35C8,  # ovl001: part of 0x800A3568 (3568's beqz goes there, 35C8 returns the node)
    0x8000C464,  # boot: the tail of __osDevMgrMain (0x8000C0D0; ultralib devmgr.c)
    0x8000E7D0,  # boot: the tail of viMgrMain (0x8000E658; ultralib vimgr.c)
    0x8000CDD8,  # boot: osSetIntMask's last four instructions (ultralib setintmask.s)
}
# Function starts IDA has no function for (spimdisasm found them alone): kept when merging
FUNCTION_STARTS = {
    0x8000CD40,  # boot: osSetIntMask (setintmask.s), which 0x8000CDD8 above ends
    0x800B43D8,  # ovl001: uncalled, after 0x800B4340's last jr $ra (waits until both voice slots idle)
}
# Source files that start with no nop padding before them (measured against ultralib:
# the merged file inlines or shares what the game's separate objects do not)
FILE_STARTS = {
    0x8000CDE0,  # setsr.o
    0x8000CDF0,  # setthreadpri.o
    0x8000AC00,  # pfsinitpak.o (merged, -O3 inlines __osPfsGetStatus into osPfsInitPak)
    0x8000D1F0,  # sirawdma.o
    0x8000D360,  # sirawwrite.o (merged, gcc shares one "EX" string with sirawread)
    # zlib 1.0.4's objects (each function checked against zlib's source)
    0x80001510,  # infblock.o (inflate_blocks_reset first)
    0x80002360,  # infcodes.o (inflate_codes_new first)
    0x800038F0,  # inftrees.o (huft_build first)
    0x80004370,  # infutil.o (inflate_flush)
    0x80028380,  # ovl001: IJG v5's jcomapi.o (jpeg_abort first), after the game's own code
    0x80000520,  # boot's C main, after the hand-written entry file entry.s
    # libultra's .s objects inside a split file (each ultralib .s its own object)
    0x80006650,  # bzero.o, after libgcc's _udivdi3.o
    0x800066F0,  # contreaddata.o
    0x800072D0,  # getsr.o, after initialize.o
    0x800073D0,  # invalicache.o, after invaldcache.o
    0x8000CD00,  # setglobalintmask.o, after setfpccsr.o
    0x8000CD40,  # setintmask.o
    0x8000DB80,  # sqrtf.o (gu), after spgetstat.o
    0x8000DE30,  # setcompare.o, after stoptimer.o
}
# A file's rodata start, where its references do not show it (file text start: rodata start)
RODATA_STARTS = {
    0x8000D1F0: 0x80011CA0,  # sirawdma.o (sinf.o's rodata ends with 8 zero bytes before it)
    0x8000D360: 0x80011CC0,  # sirawwrite.o
    # aisetfreq.o's rodata is its 2^32 double, padded to 16 (its C matches with exactly those 16
    # bytes); the data after it is other files' (boot_main, exceptasm, overlay_table, in re2.us.yaml)
    0x80011510: 0x80012110,
    # IJG jerror.c: its message strings (only its message table refers to them), after jdmaster.c's
    # jump table and its padding
    0x8002E600: 0x800B6E80,
    # setintmask.s's .rdata __osRcpImTable: 64 halfwords
    0x8000CD40: 0x80011BC0,
    # the build string "RE.092099.2310": boot's first rodata, held by its first data word (0x80012110);
    # boot_main is the first object with rodata
    0x80000520: 0x800115D0,
}
# per piece: split files that are RSP microcode (bin, not c), and hand-written assembly (hasm,
# source in src/)
UCODE_FILES = {"ovl001": {0x80031490}}  # after IJG
HASM_FILES = {"ovl001": {0x800B6260,  # gsm_synthesis.s, the GSM 06.10 synthesis filter
                         0x80042010},  # the fixed-point matrix library (add/dadd/dmult, daddu v0)
              # libultra's .s files, ultralib's source
              "boot": {0x800004F0,  # entry.s: SN's entry point and its cop0 helpers (the first
                                    # file: it starts at the text start, before its first func_)
                       0x800006C0,  # exceptasm, the game's modified one (an exception log at +0x44)
                       0x80006650,  # bzero (libc)
                       0x80007000,  # getcount
                       0x800072D0,  # getsr
                       0x800072E0,  # interrupt
                       0x80007320,  # invaldcache
                       0x800073D0,  # invalicache
                       0x80007EF0,  # maptlbrdb
                       0x8000CCF0,  # setfpccsr
                       0x8000CD40,  # setintmask (its .rdata: RODATA_STARTS)
                       0x8000CDE0,  # setsr
                       0x8000D6A0,  # bcopy (libc)
                       0x8000DB80,  # sqrtf (gu)
                       0x8000DE30,  # setcompare
                       0x8000E860,  # probetlb
                       0x8000EFA0,  # writebackdcache
                       0x8000F020}}  # writebackdcacheall
FILE_SPLIT = {"ovl001", "boot", "ovl002"}  # pieces split into their source files
RODATA_ZONE = {"ovl001": 0x800BC000,  # constants below this are files' own (measured: files mode)
               "ovl002": 0x80184AA0}  # biniosim_refresh_buffer's and the jump table: the rest is data
# pieces whose data region is not split among their files: none
NO_RODATA_SPLIT = set()
RODATA_ALIGN16 = {"boot"}  # every boot object's rodata is 16-aligned (KMC's gas 2.6)


def file_split(piece, vram, s, e, size):
    """[(file name, text start, rodata start or None)] for a piece split into its source files."""
    files = source_files(piece)
    lo, hi = vram + e, RODATA_ZONE.get(piece, vram + size)
    out, last, shared = [], None, set()
    for k, (start, names, refs) in enumerate(files):
        fname = piece if k == 0 else f"{piece}_{start:08X}"
        r = sorted(x for x in refs if lo <= x < hi)
        rstart = None
        if piece in NO_RODATA_SPLIT:
            out.append((fname, start, lo if k == 0 else None))
            continue
        if start in HASM_FILES.get(piece, ()):  # hand asm owns only a measured block (setintmask's
            out.append((fname, start, RODATA_STARTS.get(start)))  # .rdata); exceptasm's tables stay
            continue  # data, read from where they are
        # an object's rodata starts 8-aligned: a lower, unaligned reference is the file before's
        # constant used here too (ovl001 0x80055210's file uses the pi/2 float at 0x800B8EEC; its own
        # rodata starts at 0x800B8EF0 with a double, which an unaligned start would have moved)
        # a constant an earlier file also references is shared, not this file's: its own block
        # starts at its lowest reference no earlier file uses (sce0 also uses 0x800B8ADC)
        own = [x for x in r if x not in shared and (last is None or x > last)]
        shared.update(r)
        if piece in RODATA_ALIGN16:  # objects' rodata 16-aligned: a table's start can precede its first load
            first = own[0] & ~15 if own else None
        else:
            first = (own[0] + 7) & ~7 if own else None
            if own and own[-1] < first:  # only the file before's constant: no rodata of its own
                first, own = None, []
        if start in RODATA_STARTS:  # measured
            first, own = RODATA_STARTS[start], own or [RODATA_STARTS[start]]
        if own and (last is None or first > last):
            rstart = lo if last is None else first  # the first owner also takes what comes before
            last = rstart
        out.append((fname, start, rstart))
    return out


def main():
    args = sys.argv[1:]
    if args[:1] == ["files"] and len(args) in (2, 3):  # [ZONE_END]: only data below it counts
        piece = args[1]
        segs = {n: (v, s, e, size) for n, at, v, s, e, size, *_ in splat_config(read_rom())[2]}
        vram, s, e, size = segs[piece]
        lo, hi = vram + e, vram + size  # the piece's data, after its text
        if len(args) == 3:
            hi = int(args[2], 16)
        prev_hi, bad = 0, 0
        files = source_files(piece)
        for start, names, refs in files:
            r = sorted(x for x in refs if lo <= x < hi)
            span = f"0x{r[0]:08X}-0x{r[-1]:08X} ({len(r)} refs)" if r else "-"
            flag = ""
            if r and r[0] < prev_hi:
                flag, bad = "  OVERLAPS the file before", bad + 1
            if r:
                prev_hi = max(prev_hi, r[-1])
            print(f"0x{start:08X} {len(names):>4} functions  data {span}{flag}")
        print(f"re2_rom: {piece}: {len(files)} source files; {bad} whose data overlaps an earlier file's")
        return 0
    if args[:1] == ["idatail"] and len(args) == 3:  # the last IDA functions of a piece, and their sizes
        import json
        name, n = args[1], int(args[2])
        path = next(os.path.join(IDA_DIR, f) for f in os.listdir(IDA_DIR)
                    if f.startswith(name + "_") and f.endswith(".json"))
        with open(path) as f:
            d = json.load(f)
        fns = sorted((x for x in d["functions"] if x["start"] is not None), key=lambda x: x["start"])
        for x in fns[-n:]:
            mn = [i[2] for i in x["ins"]]
            print(f"0x{x['start']:08X}-0x{x['end']:08X} {x['name']:<14} {len(mn):>4} ins, "
                  f"jr {sum(1 for i in x['ins'] if i[2] == 'jr')}, first: {' '.join(mn[:6])}")
        return 0
    if args[:1] in (["splat"], ["codebin"]):
        if args[0] == "splat" and not os.path.isdir(IDA_DIR):
            sys.exit(f"re2_rom splat: no IDA exports in {IDA_DIR}; it would write the tracked yaml and symbol files without "
                     "them. A clone needs only codebin")
        rom = read_rom(args[1] if len(args) > 1 else None)
        blob, yaml, segs = splat_config(rom)
        os.makedirs(os.path.join(ROOT, "baserom"), exist_ok=True)
        with open(os.path.join(ROOT, "baserom", "code.bin"), "wb") as f:
            f.write(blob)
        if args[0] == "codebin":
            print(f"re2_rom: baserom/code.bin {len(blob):,} bytes")
            return 0
        with open(os.path.join(ROOT, "re2.us.yaml"), "w", newline="\n") as f:
            f.write(yaml)
        n = 0
        with open(os.path.join(ROOT, "symbol_addrs_ida.txt"), "w", newline="\n") as f:
            f.write("// Every IDA function inside a piece's text, with IDA's size (it follows jump tables;\n"
                    "// spimdisasm alone ends a function at its first jr $ra). Written by re2_rom.py splat.\n")
            real, written, absolute = renames(), set(), []
            for name, at, vram, s, e, size, extras, ida in segs:
                for addr, fsize in ida_functions(name, vram, s, e, blob[at:at + size]):
                    sym = f"func_{addr:08X}_{name}"
                    f.write(f"{real.get(sym, sym)} = 0x{addr:08X}; // type:func size:0x{fsize:X} segment:{name}\n")
                    written.add(sym)
                    n += 1
            for old, new in sorted(real.items()):  # renamed functions IDA has none for
                m = re.match(r"func_([0-9A-F]{8})_(\w+)$", old)
                if m and old not in written:
                    f.write(f"{new} = 0x{m.group(1)}; // type:func segment:{m.group(2)}\n")
                    n += 1
                m = re.match(r"(D|jtbl)_([0-9A-F]{8})(?:_(\w+))?$", old)  # renamed data
                if m:  # splat has no `data` type: data names go without one (jump tables are jtbl)
                    # an unsuffixed D_ is outside every segment's ROM (low memory, bss): absolute
                    # no type:jtbl for a renamed table: splat would write its entries as local .L
                    # labels of a function in another file (exceptasm's __osIntTable)
                    attrs = [f"segment:{m.group(3)}"] if m.group(3) else ["absolute:True"]
                    f.write(f"{new} = 0x{m.group(2)};" + (f" // {' '.join(attrs)}" if attrs else "") + "\n")
                    if not m.group(3):
                        absolute.append(f"{new} = 0x{m.group(2)};\n")
        with open(os.path.join(ROOT, "renamed_syms.ld"), "w", newline="\n") as f:
            f.write("/* The names of the data outside every segment (absolute in splat), for the link.\n"
                    "   Written by re2_rom.py splat. */\n" + "".join(absolute))
        print(f"re2_rom: symbol_addrs_ida.txt {n} functions")
        for name, at, vram, s, e, size, extras, ida in segs:
            print(f"{name:<8} file 0x{at:06X} vram 0x{vram:08X} text 0x{vram + s:08X}-0x{vram + e:08X} "
                  f"data {size - e:>7} {'IDA' if ida else 'heuristic'}"
                  + "".join(f"  +text 0x{vram + xs:08X}-0x{vram + xe:08X} ({xn})" for xs, xe, xn in extras))
        print(f"re2_rom: baserom/code.bin {len(blob):,} bytes, re2.us.yaml {len(segs)} segments")
        return 0
    if args[:1] == ["extract"] and len(args) in (2, 3):
        return asset_extract(read_rom(args[2] if len(args) > 2 else None), args[1])
    if args[:1] == ["roomfiles"] and len(args) in (2, 3) and args[1] in ROOM_ID_TABLES:
        return room_files(read_rom(args[2] if len(args) > 2 else None), args[1])
    if args[:1] == ["romcheck"]:
        return rom_check(args[1] if len(args) > 1 else os.path.join(ROOT, "build", "assets_re2"))
    if args[:1] == ["pack"] and len(args) in (2, 3):
        return asset_pack(read_rom(args[2] if len(args) > 2 else None), args[1])
    if args[:1] == ["assets"]:
        rom = read_rom(args[1] if len(args) > 1 else None)
        base, count, date, ents = asset_directory(rom)
        slots, ents = len(ents), list({e[1]: e for e in reversed(ents)}.values())[::-1]  # a file once, whatever slots name it
        print(f"asset directory at ROM 0x{base:X}: {count} slots, {slots} in use, {len(ents)} files, date {date!r}")
        kinds, bad, magic = {}, [], {}
        for i, at, size, kind, dsize in ents:
            name = PACKING.get(kind, f"0x{kind:X}")
            k = kinds.setdefault(name, [0, 0, 0])
            k[0], k[1], k[2] = k[0] + 1, k[1] + size, k[2] + dsize
            data = asset_decode(rom, at, size, kind)
            if data is None or len(data) != dsize:
                bad.append((i, name, len(data) if data else None, dsize))
                continue
            m = next((n for sig, n in MAGICS if data.startswith(sig)), "other")
            magic[(name, m)] = magic.get((name, m), 0) + 1
        for name, (n, s, d) in sorted(kinds.items()):
            print(f"  {name:<8} {n:>5} files, {s:>11,} bytes stored, {d:>11,} decoded")
        print("  contents (kind, magic): " + ", ".join(f"{k}/{m} {n}" for (k, m), n in sorted(magic.items())))
        print(f"  decoding failures: {len(bad)}" + (f" e.g. {bad[:5]}" if bad else ""))
        lo = min(at for _, at, *_ in ents)
        hi = max(at + size + (size & 1) + 8 for _, at, size, *_ in ents)
        covered = sum(size + (size & 1) + 8 for _, at, size, *_ in ents)
        print(f"  container ROM 0x{lo:X}-0x{hi:X} ({hi - lo:,} bytes): files and trailers {covered:,}, "
              f"the rest {hi - lo - covered:,} (gaps between files)")
        return 0
    if args[:1] == ["inventory"]:
        rom = read_rom(args[1] if len(args) > 1 else None)
        tot = [0, 0, 0, 0]
        undec = [0, 0]
        print(f"{'piece':<11} {'rom':>9} {'stored':>9} {'vram':>10} {'size':>9} {'code':>9} {'jr ra':>6} {'prologues':>9}")
        for name, off, size, vram, data, full in pieces(rom):
            code, jr, pro = measure(data) if data else (0, 0, 0)
            if data:
                tot = [tot[0] + len(data), tot[1] + code, tot[2] + jr, tot[3] + pro]
            else:
                undec = [undec[0] + 1, undec[1] + full]
            print(f"{name:<11} 0x{off:07X} {size:>9} {('0x%08X' % vram) if vram else '-':>10} {full:>9} "
                  f"{(code if data else '?'):>9} {(jr if data else '?'):>6} {(pro if data else '?'):>9}")
        print(f"read: {tot[0]:,} bytes decompressed, {tot[1]:,} in code runs, {tot[2]:,} jr $ra, {tot[3]:,} prologues")
        slot2 = second_slot(rom)
        unex = [s for s in slot2 if s[1] is None or s[3]]
        print(f"second slot: {len(slot2)} patches; {len(slot2) - len(unex)} are an enemy overlay moved "
              f"(every changed word explained), so not new code; not explained: "
              f"{' '.join(f'{p}(overlay {b}, {bad} of {c} words)' for p, b, c, bad in unex) or 'none'}")
        return 0
    if args[:1] == ["patchdiff"] and len(args) in (2, 3):
        import rabbitizer
        rom = read_rom()
        table = {e[0]: e for e in overlays(rom)}
        n, k = int(args[1]), int(args[2]) if len(args) == 3 else 20
        _, off, size, load, end = table[n]
        b = next(s[1] for s in second_slot(rom) if s[0] == n)
        base, bload = overlay_data(rom, b)
        moved = apply_patch(base, rom[off:off + size])
        print(f"record {n} on overlay {b}: base at 0x{bload:08X}, moved to 0x{load:08X} (delta 0x{load - bload:X})")
        shown = 0
        for o in range(0, len(base) - 3, 4):
            x, y = struct.unpack_from(">I", base, o)[0], struct.unpack_from(">I", moved, o)[0]
            if x != y and shown < k:
                dx = rabbitizer.Instruction(x, vram=bload + o).disassemble()
                dy = rabbitizer.Instruction(y, vram=load + o).disassemble()
                print(f"  +0x{o:05X}  {x:08X} {dx:<34} -> {y:08X} {dy}")
                shown += 1
        return 0
    if args[:1] == ["unpack"] and len(args) in (2, 3):
        rom = read_rom(args[1] if len(args) == 3 else None)
        outdir = args[-1]
        os.makedirs(outdir, exist_ok=True)
        n = 0
        for name, off, size, vram, data, full in pieces(rom):
            if data:
                tag = f"_{vram:08X}" if vram else f"_rom{off:07X}"
                with open(os.path.join(outdir, name + tag + ".bin"), "wb") as f:
                    f.write(data)
                n += 1
        print(f"re2_rom: {n} pieces written to {outdir}")
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main())
