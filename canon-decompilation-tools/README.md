# Canon decompilation tools

These are the tools written for, and used on, this decompilation of Resident Evil 2 (N64, USA). There are two, each with many modes: `canon.py`
builds the game and does everything to its code, `re2_rom.py` reads and writes the cartridge and its files. A new job becomes a mode of one of
them.

Everything else the build uses is someone else's work, used as published but for a patch to each of the two GCCs (`patches/`): splat, SN64's
compilers, KMC GCC, GCC 2.8.1, GNU binutils, and libultra and zlib from their own sources. `CREDITS` names their authors.

## Building the ROM

### Prerequisites

The build runs on **Windows**, where it was made and proven. It has not been tried on macOS or Linux: SN64's compiler is a Windows program, and
setup builds the other compilers only on Windows.

- Python 3.12 or later (proven with 3.13) and Git.
- MSYS2, to build two old compilers, two old assemblers and zlib 1.0.4's packer from their source. Use either one:
  - devkitPro's MSYS2 at `C:/devkitPro/msys2` (the one proven here), after `pacman -S --needed make gcc` in its shell: it comes without gcc;
  - MSYS2 from https://www.msys2.org at `C:/msys64`, then `pacman -S --needed make gcc` in its shell.
- An MSYS2 anywhere else: set `MSYS_RUNTIME` to its `usr/bin`.
- A short path, such as `C:/re2-decomp`: setup unpacks files whose paths pass Windows' 260-character limit under a deep folder.
- About 1 GB of free space.

### The game

Put Resident Evil 2 (USA, version 1.0) in the repository root as `baserom.us.z64`. It must be the big-endian `.z64` with sha1
`93187c4145cad272a255c17657cd9a1011b3fb3a`, the hash in `re2.us.sha1`. It is never committed (`.gitignore` lists ROM images).

### Setup, once

    git clone -c core.autocrlf=false -c core.eol=lf <this repository> re2-decomp
    cd re2-decomp
    python -m venv .venv
    .venv/Scripts/python -m pip install -r requirements.txt
    .venv/Scripts/python canon-decompilation-tools/canon.py setup

The two `-c` options keep the files' LF line ends, which the old compilers need. Setup checks the submodules out with LF itself.

`setup` fetches each tool at a pinned version into `vendor/`, which git ignores. Every download and clone runs without asking for input. The pins
are in `canon.py`.

| Tool | From | Pinned by |
|---|---|---|
| SN64: `cc1n64`, `cc1pln64`, `cppn64`, `asn64` (the game) | marijnvdwerf/sn64, a release | sha256 of each file |
| GNU binutils for mips | DragonMinded/libdragon's `gcc-toolchain-mips64-win64.zip` | sha256 |
| KMC GCC 2.7.2 (libultra) | decompals/mips-gcc-2.7.2, built here with `patches/kmc-gcc-2.7.2-msys2.patch` | commit |
| KMC's gas 2.6 (libultra) | decompals/mips-binutils-2.6, built here | commit |
| GCC 2.8.1 (libgcc) | pmret/gcc-papermario, built here with `patches/gcc-2.8.1-before-1997-07-11.patch` | commit |
| gas 2.8.1 (libgcc) | GNU binutils 2.8.1 from ftp.gnu.org, built here | sha256 |
| zlib 1.0.4's deflate | `lib/zlib`, built here: the packer the game's files were made with | the submodule's commit |

- libdragon publishes its zip as a prerelease and replaces it in place. If it changes, setup refuses the new archive and prints its sha256. Then put a
  copy of the old zip in `vendor/downloads/`, or write the new sha256 in `BINUTILS_ZIP` in `canon.py`, and run setup again: a build that still matches
  shows that the new one will do.
- A tool already at its pin is not fetched again.
- It took 6 minutes on the machine it was proven on.

### Build

    .venv/Scripts/python canon-decompilation-tools/canon.py rom

This goes from the ROM to a checked ROM: the code split with splat into `asm/`, the 7,607 files extracted into `build/assets_re2/`, everything
compiled and linked, and the whole cartridge made again from those parts. It took 6 minutes. A good build says:

    canon build: build/code.bin MATCHES baserom/code.bin (1,956,288 bytes)
    romcheck: build/re2.us.z64, 67,108,864 bytes, differing from the ROM: 0; sha1 93187c4145cad272a255c17657cd9a1011b3fb3a MATCHES

### After an edit

    .venv/Scripts/python canon-decompilation-tools/canon.py build                          the code: MATCHES, or where it differs (function by function while its length is unchanged)
    .venv/Scripts/python canon-decompilation-tools/re2_rom.py romcheck build/assets_re2    the cartridge from your code and files, in build/re2.us.z64

`build` recompiles only what changed. Do not run `rom` again after editing a file in `build/assets_re2/`: it extracts them all afresh, over your
changes. A changed game is packed the same way as the original, and `romcheck` then says how many bytes differ.

## Running them

- Run both from the repository root, with the Python environment above.
- `python canon-decompilation-tools/canon.py` with no mode prints what the main modes do and take, and so does `re2_rom.py`.
- `RE2_TOOLCHAIN` names another `vendor/` folder. `RE2_CC1`, `RE2_CFLAGS`, `RE2_AS` and `RE2_ASFLAGS` replace a part of the compile for one
  measurement only, never for the build.
- The matching modes also use decomp-permuter and m2c, in the same `vendor/` folder; setup does not fetch them, because the build does not need them.

| File | Job |
|---|---|
| `canon.py` | The build, and everything done to a function between "it is in C" and "it matches" |
| `re2_rom.py` | The cartridge: its code pieces, its 7,607 files into real formats and back, the finished ROM |
| `SN64_NOTES.md` | What made functions match under SN64 and GCC 2.8.1 |
| `fake_kept.txt` | The FAKE marks that stay, each with the decompilation that keeps one like it |
| `patches/` | One patch lets KMC GCC 2.7.2 compile under MSYS2; the other puts GCC 2.8.1 back to how it was before 11 July 1997, the compiler of the game's libgcc |

## canon.py: the ones you reach for first

| Mode | What it does |
|---|---|
| `rom`, `build` | From a ROM to a checked ROM; the code alone |
| `check FUNC FILE` | One function compiled and compared with the game. `RE2_DIFF=1` prints both sides, the game's on the left. For a few functions it reports some words although the build matches |
| `same base`, then `same [FILE ...]` | The compiler's output kept while everything matches, then compared after an edit: which functions changed, in about 30 seconds for the whole game |
| `vary FILE FUNC VARFILE` | Many forms of one function compiled at once, the nearest to `same base`'s output first (run that before it) |
| `trace FUNC FILE` | A near miss measured with the compiler's own dumps: which value sits in which register and why |
| `force FUNC FILE PIN ...` | The compiler's own choices pinned, in a hooked copy of it: shows which single decision a miss comes down to. Never used in the build |
| `idiom FUNC FILE` | The C that matched functions use for the instructions this one differs in |
| `m2c @LIST`, `permuter FUNC FILE` | A first draft of each function named in the file LIST, one a line, in `build/m2c/`; a folder ready for decomp-permuter |
| `twins` | Functions whose code is the same but for addresses |
| `bits` | Which flag words are still used with bare numbers, and the names of `include/flags.h` put in their place |
| `done` | Is it done? Every criterion measured from the whole ROM's code |

`build` is the arbiter. `same` does not cover the files KMC GCC compiles (libultra) or the hand-written `.s`.

## re2_rom.py: the files in real formats

    python canon-decompilation-tools/re2_rom.py extract DIR     every file of the cartridge, in a format you can open
    python canon-decompilation-tools/re2_rom.py pack DIR        each file made again from DIR and compared
    python canon-decompilation-tools/re2_rom.py romcheck DIR    the whole cartridge from build/ and DIR

| What | Format |
|---|---|
| Models | glTF, with their animations in JSON beside them |
| Pictures: textures, menu screens, backgrounds | PNG, and the backgrounds as the JPEGs they are |
| Sound effects, voices and music samples | WAV. The game's own compressed samples are kept inside each file |
| Songs, sound banks | JSON |
| Films | MPEG-1 video (`.m2v`) |
| Rooms: scripts, collision, floors, lights, cameras, camera masks, messages | JSON |
| The files and diaries the player reads | Text |

Change one, run `romcheck`, and the changed game is in `build/re2.us.z64`. Three kinds have a limit. A WAV is read back from its `re2a` chunk, the
game's own compressed sample, so a change to the sound you hear is not carried over: there is no encoder yet. A PNG has to keep its size,
its kind (indexed, grey, grey and alpha, RGB or RGBA), its bits a pixel and its text chunk; an item's picture also its palette. In a glTF only
the vertices are read back: their number and its `extras` have to stay. When a changed file cannot go back, `pack` and `romcheck` name it and
say why. The files are packed as the game's own tools packed them, so an
untouched file comes back byte for byte.
