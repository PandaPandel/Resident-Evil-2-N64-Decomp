# Resident Evil 2 (N64): decompilation

A matching decompilation of **Resident Evil 2** (Nintendo 64, USA, 1999, version 1.0). The C and C++ in
this repository build back into the original ROM byte for byte:

    build/re2.us.z64    sha1 93187c4145cad272a255c17657cd9a1011b3fb3a

## History

Every file here arrives in one commit because the work was done in a private repository first. Its first commit was
on 2026-10-21 and its last on 2026-12-24 (UTC): about nine weeks from the first commit to the finished decompilation.

## State

- **Code:** all 3,898 functions of the game build from source and match the original instruction for instruction. 3,848
  are C or C++. The other 50 were written in assembly by their authors (the start-up code; libultra's exception handler,
  its register, TLB, cache, memory and square-root routines, and its RSP boot program; the fixed-point matrix code; the
  voice decoder's filters), kept as `.s` source as the other N64 decompilations keep theirs.
- **Language:** the game is partly C++. 92 of its files are `.cpp`, each because its own bytes show it: where its
  variables stand, the order of its strings, a constructor, or a function that no C gives. `toolchains.txt` says for each
  file what shows it. A file that shows nothing either way is C.
- **Data:** every table, string and variable is defined in the source, where its file had it. The exceptions are five
  libultra variables at fixed addresses from 0x80000300 (`osTvType` and its neighbours), which Nintendo's boot code fills
  in.
- **Text:** the game's messages are written as words, `_("The desk is locked.{END 0}")`, English and the Japanese that was
  left in the cartridge. `charmap.txt` holds the game's letters and text commands; the build turns the words into them.
- **RSP microcode:** each program has its own named file in `src/rsp/` that says what it is and who loads it; the
  program itself is cut from your ROM. libultra's small RSP boot program is source, `src/rspboot.s`. Nintendo's boot
  code (IPL3) is cut from your ROM too.
- **Names:** functions, globals, struct members, parameters and locals have names. Where the authors' own name
  is known, that name is used.
- **Assets:** all 7,607 files are extracted into real formats and rebuilt from them byte for byte: models and animation
  (glTF and JSON), pictures (PNG, JPEG), sound (WAV, with the game's own compressed samples kept inside each file, and
  JSON), films (MPEG-1), room scripts, collision, lights, cameras and text (JSON and TXT). They are packed as the game's
  own tools packed them: with zlib 1.0.4's deflate, with the game's own run-length code, or stored as they are.
- **Headers:** one header per module; each function and variable is declared once.
- **FAKE marks:** 17 places where the source is shaped to match the compiler's output and says so with the mark. All are
  of a kind that other N64 decompilations keep, listed with their precedent in `canon-decompilation-tools/fake_kept.txt`.
  In four of them the original statement left no code behind, so its words cannot be known; the comment there says so.
  Other comments say how many instructions differ when a line is written another way: that is why it is written as it is.

After a build (below), `python canon-decompilation-tools/canon.py done` counts the code, the data, the names, the FAKE
marks, the extracted files and the prototypes. `canon.py build` and `re2_rom.py romcheck` prove the bytes.

## Building (Windows)

You need your own copy of the game, and Python 3.12 or later, Git and MSYS2 (https://www.msys2.org, with
`pacman -S --needed make gcc` run in its shell; devkitPro's MSYS2 works too, after the same command). KMC GCC 2.7.2, the
compiler libultra was built with, has no Windows release, so setup builds it from source with MSYS2.

    # in PowerShell or Git Bash (cmd.exe does not take these paths)
    # clone into a short path (C:/re2-decomp, say): setup unpacks C++ headers whose paths pass
    # Windows' 260-character limit under a deep folder
    git clone -c core.autocrlf=false -c core.eol=lf <this repository> re2-decomp
    cd re2-decomp
    # put the game here as baserom.us.z64
    python -m venv .venv
    .venv/Scripts/python -m pip install -r requirements.txt
    .venv/Scripts/python canon-decompilation-tools/canon.py setup
    .venv/Scripts/python canon-decompilation-tools/canon.py rom

`setup` checks out libultra (`lib/ultralib`) and zlib (`lib/zlib`) and puts every toolchain in `vendor/`:
- SN64's compiler (marijnvdwerf/sn64), the game's own;
- libdragon's MIPS binutils;
- KMC GCC 2.7.2 and its gas 2.6 (decompals), for libultra, built from source;
- GCC 2.8.1 (pmret/gcc-papermario, with the patch in `canon-decompilation-tools/patches/`) and GNU gas 2.8.1, for the
  game's libgcc, built from source;
- zlib 1.0.4's deflate, which packs the files, built from `lib/zlib`.

Each download is checked by its sha256 and each source by its commit.

`rom` splits the ROM, builds the code and compares it, and extracts the assets. It ends with
`romcheck`, which makes the whole 64 MB cartridge, `build/re2.us.z64`, from the built code and the
extracted files, and checks it against `re2.us.sha1`: `differing from the ROM: 0`. No byte is copied
from your ROM at this step.

After an edit to the source, `canon.py build` says whether the code still matches: it names each function that differs
while the code keeps its length, else the overlay and its first differing byte. After that, or after an edit to a file in
`build/assets_re2/`, `re2_rom.py romcheck` writes the changed game to the same place.

## Compilers

- **The game:** SN Systems' cc1n64 ("GNU C 2.8.1 SN32 BUILD 4.0.0010 (N64)") at `-O2 -G0` (zlib's `zutil.c` at `-O1`). The
  C++ files use the same release's cc1pln64. The assembler, asn64, is reproduced by `sn_fix` in `canon.py`. `canon.py
  snverify all` compares the reproduction with asn64 itself: 159 of 164 files give the same words. In three more a few
  words differ, and there the game has ours; asn64 refuses the other two.
- **libultra (boot):** KMC GCC 2.7.2 at `-O3` with KMC's gas 2.6. Two files of the voice decoder use it too.
- **libgcc (`__divdi3`, `__udivdi3`, `__umoddi3`):** GCC 2.8.1 with one ChangeLog entry undone, and GNU gas 2.8.1.

`toolchains.txt` lists which files use which.

## Layout

| Path | What is there |
|---|---|
| `src/` | The game's C and C++: boot (with libultra) and the overlays, one file per original source file where the split is known |
| `include/` | Headers: structures, one header per module |
| `re2.us.yaml`, `symbol_addrs.txt`, `symbol_addrs_ida.txt`, `undefined_syms.txt`, `renamed_syms.ld` | What splat and the linker read: how the ROM is split, and the names with their addresses |
| `asm/`, `assets/`, `build/` | Generated from your ROM; never committed |
| `canon-decompilation-tools/` | The build (`canon.py`), the ROM and asset tools (`re2_rom.py`), the matching tools; start with its `README.md`. `SN64_NOTES.md` is what we learned about the compilers |
| `lib/ultralib`, `lib/zlib` | libultra and zlib 1.0.4, from their own source (submodules) |
| `LICENSE`, `LICENSES/`, `CREDITS` | The terms, the libraries' own terms, and everyone whose work this stands on |

## Credits and license

`CREDITS` names the authors of the tools and libraries this build uses.

What we wrote for this decompilation (the tools, the notes, the comments and the names we gave) is released under CC0 1.0
Universal (`LICENSE`). That does not cover the game, which belongs to its owners, nor other people's code. The game was
built with the libraries below, and their files in `src/` and `include/` stay under their own authors' terms. A file whose
notice gives another author's copyright or licence is under that licence, not CC0.

- **JPEG:** this software is based in part on the work of the Independent JPEG Group (release 5). Its README, with the
  terms, is `LICENSES/ijg/README`; what differs from the original is in `LICENSES/ijg/CHANGES`.
- **zlib**, by Jean-loup Gailly and Mark Adler: the game's copy is older than 1.0.1, and its files here are 1.0.4's
  (`adler32.c` is 1.0-pre's), altered as each file says: `LICENSES/zlib`.
- **libgcc**, from GCC 2.8.1, by the Free Software Foundation: GNU General Public License, version 2 or later, with
  libgcc's linking exception. The files are `include/libgcc/` and `src/libgcc_*.c`; the licence is
  `include/libgcc/COPYING`. The patches in `canon-decompilation-tools/patches/` are to GCC itself and are under the same
  General Public License, without that exception.
- **The film decoder** derives from mpeg2decode, by the MPEG Software Simulation Group: `LICENSES/mssg`.
- **The voice decoder** follows GSM 06.10 as libgsm writes it, by Jutta Degener and Carsten Bormann, Technische
  Universitaet Berlin: `LICENSES/gsm`.
- **libultra**, the Nintendo 64 library, is by Nintendo and Silicon Graphics. Its files here are the ones `toolchains.txt`
  marks `kmc`, with `src/libm_vals.s` and `src/rspboot.s`. They follow decompals' ultralib
  (https://github.com/decompals/ultralib), but for `src/rspboot.s`, which follows the Super Mario 64 decompilation's. No
  licence comes with them, and we do not offer one.
- **MusyX**, the sound driver, is by Factor 5. Its files are `include/musyx.h` and those marked `# MusyX` in
  `toolchains.txt`. Many names here come from its public decompilation (https://github.com/AxioDL/musyx, CC0).
- `include/macro.inc`, `include/labels.inc` and `include/include_asm.h` derive from splat, by Ethan Roseman (MIT):
  `LICENSES/splat`.

The source holds the game's short on-screen messages and its tables of numbers. The ROM, the 7,607 asset files, Nintendo's
boot code (IPL3) and the RSP microcode are not included: the build reads them from your own copy of the game. The one RSP
program that is here as source is libultra's small boot program, `src/rspboot.s`.
