"""canon - the decomp's one entry point: check a function's C against the game, draft every
function with m2c and keep what matches.

    python canon-decompilation-tools/canon.py check FUNC CFILE     compile CFILE (one function and its
                                                                  declarations) and compare FUNC with
                                                                  the game's bytes
    python canon-decompilation-tools/canon.py m2c [SEG ...] [-j N]  m2c (put it in vendor/m2c yourself; setup
                                                                  does not) on every function of SEG
                                                                  (default: all), check each, write the drafts to
                                                                  build/m2c/<seg>/<func>.c and the results
                                                                  to build/m2c/results.tsv

The compiler is SN64: SN Systems' cc1n64, "GNU C
2.8.1 SN32 BUILD 4.0.0010 (N64)" (vendor/sn64), and its assembler asn64 reproduced:
    cpp -> cc1n64 -O2 -G0 -mno-fix4300 -> sn_fix -> gas -march=vr4300 -O1
(sn_fix rewrites cc1n64's output the way asn64 assembles it; snverify proves it against asn64
itself, which writes Psy-Q LNK objects the linker cannot take.)
The object is linked at the function's own address. Every undefined name ending in an address
(func_80025E6C_ovl001, D_800C7614_ovl001) is defined at that address. The C's own rodata and data
cannot be placed where the game's are, so the object is linked twice with them at two addresses:
a word that changes between the two links refers to them, and it matches when everything but its
address half matches. The game's bytes come from baserom/code.bin at the offset splat wrote in
the function's .s.

The toolchains are in this repository's vendor/ (setup fills it), else in the nearest vendor/ above it (a
worktree's); RE2_TOOLCHAIN overrides the folder. Jobs run at below-normal priority, with no console window.

    python canon-decompilation-tools/canon.py build [-j N]       every src/*.c, asm/data/*.s and
                                                                  assets/*.bin to build/, linked by
                                                                  re2.ld; build/code.bin compared with
                                                                  baserom/code.bin, piece by piece

    python canon-decompilation-tools/canon.py same base           every src/*.c compiled as it is now (a
                                                                  state that MATCHES), kept to compare with
    python canon-decompilation-tools/canon.py same [FILE ...]     compiled again: the functions whose output
                                                                  is not the base's (RE2_DIFF=1: how). 30 s
                                                                  for the game; the build stays the arbiter
    python canon-decompilation-tools/canon.py vary FILE FUNC VARFILE [NAME]
                                                                  many forms of FUNC compiled at once, the
                                                                  nearest to the base first; NAME: written
    python canon-decompilation-tools/canon.py cxx [write] [FILE ...]  C or C++? both compiled, odd loops made
                                                                  plain (write: those that match, written)
    python canon-decompilation-tools/canon.py home [-s STATICS] FILE ...  a file's tables from below the code to where
                                                    the ROM's order says they were written
    python canon-decompilation-tools/canon.py castout [FILE ...]  casts and masks that change nothing taken
                                                                  out, each proven against the base

    python canon-decompilation-tools/canon.py fixasm              after every splat split: a branch
                                                                  in asm/nonmatchings/ whose target
                                                                  is outside its own function becomes
                                                                  its raw .word

    python canon-decompilation-tools/canon.py hasmclean src/F.s   the .s splat writes for a hasm file
                                                                  (hand-written code) made source: no
                                                                  ROM/VRAM/word comments, no
                                                                  nonmatching lines or spimdisasm notes

    python canon-decompilation-tools/canon.py scheck SRC.s FILE [TC] a source .s against the game's
                                                                  text of yaml file FILE: MATCH or
                                                                  where it differs (TC: a toolchain)

    python canon-decompilation-tools/canon.py worktree NAME        a git worktree beside this repository,
                                                                  ../wt/re2-NAME (branch wt/NAME),
                                                                  with the generated files a build
                                                                  needs (asm/, baserom/, assets/, the
                                                                  linker inputs) copied in
    python canon-decompilation-tools/canon.py worktree-remove NAME

    python canon-decompilation-tools/canon.py apply DIR PIECE ...   every DIR/<func>.c (a checked
                                                                  MATCH) put into src/<piece>.c in place
                                                                  of its INCLUDE_ASM, its declarations
                                                                  above it; a function whose
                                                                  declarations clash goes back to asm
    python canon-decompilation-tools/canon.py twinapply FUNC CFILE OUTDIR   FUNC's matched C, made
                                                                  for each of its twins (the names in
                                                                  the operands mapped one to one), and
                                                                  checked; OUTDIR/<twin>.c for each MATCH
    python canon-decompilation-tools/canon.py twins [FUNC | groups]   functions whose code is the same
                                                                  but for addresses (the room
                                                                  overlays repeat code): the asm
                                                                  summary, FUNC's group, or every group

    python canon-decompilation-tools/canon.py permuter FUNC CFILE    permuter/<FUNC>/ for
                                                                  decomp-permuter (base.c, target.o
                                                                  from the game's .s, compile.sh)
    python canon-decompilation-tools/canon.py compile IN.c -o OUT.o the compile step alone
    python canon-decompilation-tools/canon.py permqueue LIST MINUTES decomp-permuter (put it in
                                                                  vendor/decomp-permuter yourself; setup
                                                                  does not) on each function of LIST in turn (base: its m2c draft),
                                                                  MINUTES each, stopping at score 0;
                                                                  results in permuter/<func>/output-*

    python canon-decompilation-tools/canon.py snverify CFILE|all ... the asn64 reproduction proven:
                                                                  each file's compiler output assembled
                                                                  by SN's own asn64 (its Psy-Q LNK
                                                                  object read) and by sn_fix + gas,
                                                                  code compared word for word

    python canon-decompilation-tools/canon.py hdrclash              extern data declared in more
                                                                  than one header; CLASH where the
                                                                  types differ
    python canon-decompilation-tools/canon.py protos                every function declared in more
                                                                  than one file: each declaration and
                                                                  its place, and where it is defined;
                                                                  also copies in a .c that does not
                                                                  define it (build/protos_local.txt,
                                                                  build/protos_oneproto.txt), a function
                                                                  declared twice in a file, a prototype
                                                                  after its definition, and declarations
                                                                  differing from their definition
    python canon-decompilation-tools/canon.py oneproto LIST         LIST lines HEADER<tab>DECLARATION: the
                                                                  function's declarations all go and the
                                                                  given one stands in HEADER; then build
    python canon-decompilation-tools/canon.py nonmatching [LOG]     every src file compiled with its parked
                                                                  C in, the failures listed; LOG gets every
                                                                  error, for refield
    python canon-decompilation-tools/canon.py tablecalls [fix]      every call with no arguments in the C
                                                                  whose callee reads a0-a2 the game left
                                                                  in place: an argument a portable build
                                                                  would not pass; fix passes them, then
                                                                  build and nonmatching
    python canon-decompilation-tools/canon.py todo OUT [-j N]       every function still in asm, nearest
                                                                  first: OUT lines `file func bytes kind
                                                                  verdict distance`, a parked function's
                                                                  read by check now, a bare one's m2c's
    python canon-decompilation-tools/canon.py checkc OUT [-j N]     every function in C checked alone by
                                                                  check: OUT lines `file func verdict
                                                                  detail` for each that is not MATCH
    python canon-decompilation-tools/canon.py lists TODO N PREFIX   TODO split into N work lists,
                                                                  one owner a file
    python canon-decompilation-tools/canon.py merge PREFIX N        wt/<PREFIX>1..N into HEAD, TZ=UTC;
                                                                  conflicts aborted and listed
    python canon-decompilation-tools/canon.py noif0 FILE            FILE without its `#if 0` blocks
    python canon-decompilation-tools/canon.py dropinclude HEADER    no file includes HEADER any more
    python canon-decompilation-tools/canon.py address               the names no object defines (the linker is
                                                                  told an address), with their files
    python canon-decompilation-tools/canon.py done                  is it done? Every criterion measured, from
                                                                  the whole ROM's code

    python canon-decompilation-tools/canon.py movefiles PIECE OLD.c  after a piece is split into its
                                                                  source files: the C functions of the
                                                                  saved OLD.c put into the new files
                                                                  in place of their INCLUDE_ASM

    python canon-decompilation-tools/canon.py trace FUNC CFILE      a near miss measured with cc1n64's own
                                                                  dumps: for each instruction, the game's
                                                                  and ours, the pseudo register behind
                                                                  ours, the C line that made it, and the
                                                                  pseudos the allocator weighed (uses,
                                                                  live length): for a function that differs
                                                                  only in registers or instruction order

    python canon-decompilation-tools/canon.py force FUNC CFILE VAR=REG [VAR=REG ...]
                                                                  check with FUNC's named locals pinned to
                                                                  registers in a copy (register asm, never
                                                                  in src): MATCH proves the allocation is
                                                                  the whole difference; `none` the control
    python canon-decompilation-tools/canon.py force FUNC CFILE PIN [PIN ...]   the compiler's own decisions
                                                                  pinned in a hooked copy of cc1n64 (up to 3
                                                                  of each kind; numbers as trace prints them):
                                                                  first=P   global sorts pseudo P first
                                                                  local=P   local-alloc's qty whose
                                                                            qty_first_reg is P (the LAST
                                                                            pseudo tied into it) first
                                                                  sched=U:low|top|N, sched2=U:...  insn uid U's
                                                                            priority before / after reload
                                                                  lreg=P:R  local-alloc gives qty P register R
                                                                  greg=P:R  global's main pass gives P R
                                                                  rgreg=P:R the same in retry_global_alloc
                                                                  A greg/rgreg pin onto a register a conflicting
                                                                  pseudo holds is refused. KIND=all sweeps one
                                                                  kind, the other pins held
    python canon-decompilation-tools/canon.py idiom FUNC CFILE [INDEX[,INDEX..]] [strict]
                                                                  the C matched code uses for the game's
                                                                  instructions FUNC differs in: the slice
                                                                  around check's first differing word (or
                                                                  the given word indices), searched in every
                                                                  matched function's game asm, each hit's C
                                                                  lines from a -g compile (.loc)
    python canon-decompilation-tools/canon.py sweep FUNC GENFILE [-j N] [--top N]
                                                                  every variant GENFILE's gen() yields, as
                                                                  (name, the whole C text), checked and
                                                                  ranked by aligned distance; all of them
                                                                  in build/sweep_<func>.txt. GENFILE runs
                                                                  from the repo root with S = its folder
    python canon-decompilation-tools/canon.py sweep FUNC GENFILE pick NAME OUT
                                                                  one variant's C written to OUT
    python canon-decompilation-tools/canon.py dead FUNC CFILE "COND" "BODY" [-j N]
                                                                  `if (COND) { BODY }`, a check combine proves
                                                                  false, put before each statement in turn
                                                                  (build/dead_<func>.txt)
    python canon-decompilation-tools/canon.py wraps FUNC CFILE [-j N]  the loop-depth lever swept: each
                                                                  simple statement of FUNC wrapped alone in
                                                                  do { } while (0) (flow counts its refs at
                                                                  one more loop depth; sched and cse stop at
                                                                  its notes), an empty one before each, then
                                                                  every pair of the singles not worse than
                                                                  the base; each checked, ranked into
                                                                  build/wraps_<func>.txt, the best printed

    python canon-decompilation-tools/canon.py setup                a fresh clone made buildable: lib/ultralib
                                                                  with LF ends, each toolchain at a pinned
                                                                  version into vendor/ (git-ignored),
                                                                  KMC gcc 2.7.2 and gas 2.6 built with MSYS2

    python canon-decompilation-tools/canon.py rom [ROM] [-j N]      the whole ROM from a fresh clone, one
                                                                  command: code.bin from ROM,
                                                                  splat, fixasm, the assets extracted,
                                                                  build, then romcheck (both must match)

    python canon-decompilation-tools/canon.py m2cfields FILE BASE STRUCT
                                                                  in FILE, each M2C_FIELD(BASE, T *, 0xNN)
                                                                  becomes BASE->field where STRUCT (from
                                                                  include/, its /* 0xNN */ offset comments)
                                                                  has a field at 0xNN of exactly type T

    python canon-decompilation-tools/canon.py treenames SPEC OUT       SPEC's lines `TOP NEW LEVEL...` (a table of
                                                                  pointers and what each index of it is: player,
                                                                  stage (0 is stage 1), stage0 (1 is), room, em, em10,
                                                                  pl, w, n; NEW=CHILD gives the
                                                                  children CHILD with the label for its *) -> OUT: a pair for TOP and
                                                                  for every D_ name under it; a line of two words
                                                                  is a pair as it stands
    python canon-decompilation-tools/canon.py namecheck TSV ... [hold=FILE,...]
                                                                  naming maps (function<tab>name) checked:
                                                                  the function is in src and not renamed,
                                                                  the name a fresh unique identifier; clean
                                                                  pairs to build/namecheck_pairs.txt, those
                                                                  in a held src file to namecheck_held.txt

    python canon-decompilation-tools/canon.py unfake CFILE LINES      CFILE checked with LINES (12, 12,40 or
                                                                  12-14) deleted in memory: the function
                                                                  holding the first line, MATCH or DIFF;
                                                                  a FAKE mark's plain form measured

    python canon-decompilation-tools/canon.py refield LOG OLD=NEW ...
                                                                  on each line a build LOG says has no
                                                                  member OLD, ->OLD and .OLD become NEW
                                                                  (e.g. unk16=unk14.uh[1]); then build
    python canon-decompilation-tools/canon.py fields settle PAIRS...      lines a rename broke, settled from
                                                                  HEAD's text by trial compiles
    python canon-decompilation-tools/canon.py fields HEADER STRUCT PAIRS
                                                                  STRUCT's members renamed in HEADER by
                                                                  PAIRS' `OLD NEW` lines, then their uses
                                                                  by nonmatching + refield; then build
    python canon-decompilation-tools/canon.py fields batch FILE    many structs in one run: FILE's
                                                                  `## HEADER STRUCT` sections of `OLD NEW`
                                                                  lines (`INNER.OLD NEW` for a nested
                                                                  struct), uses picked by declared type
    python canon-decompilation-tools/canon.py fields merge HEADER OLD NEW [dry]
                                                                  OLD, a second view of NEW, folded in:
                                                                  members by offset, then the type name
    python canon-decompilation-tools/canon.py params PAIRS        `FUNC OLD NEW` lines: a function's
                                                                  parameters and locals renamed, all at
                                                                  once, in its definition, the comment
                                                                  above it and its prototypes
    python canon-decompilation-tools/canon.py comments BASE [apply FILE]
                                                                  words a rename changed inside comments
                                                                  since commit BASE, one per line; apply
                                                                  puts the old word back on FILE's lines
    python canon-decompilation-tools/canon.py names FILE ... [dry]
                                                                  files of names (sections `## params`
                                                                  of FUNC OLD NEW, `## data`, `## types` and
                                                                  `## functions` of OLD NEW; NEW `-` drops;
                                                                  a later file overrides) checked for clashes,
                                                                  then added to renames.txt (`old new` lines; a
                                                                  file you make), params and rename; then
                                                                  the fresh split, fixasm and build by hand
    python canon-decompilation-tools/canon.py datac FILE|all [dry]
                                                                  FILE's INCLUDE_RODATA pieces written as
                                                                  C definitions from the game's bytes and
                                                                  their declared types; all: file by file,
                                                                  kept only where the build MATCHES
    python canon-decompilation-tools/canon.py filenames MAP [dry]  source files renamed: MAP's `OLD NEW`
                                                                  lines (stems; `OLD.h NEW.h` for a
                                                                  header), everywhere a file is named;
                                                                  then the fresh split and build by hand
    python canon-decompilation-tools/canon.py locals FILE|all [dry]
                                                                  `T x = D_...;` with D_ an INCLUDE_RODATA
                                                                  piece: the initialiser written on the
                                                                  local, the piece and its extern dropped;
                                                                  then build by hand

    python canon-decompilation-tools/canon.py bits write|count [FILE ...]  the names of include/flags.h put in the
                                                                  source in the place of the numbers, or counted
    python canon-decompilation-tools/canon.py bits left [WORD]    every word still used with a bare number, by how
                                                                  often; with a WORD its lines
    python canon-decompilation-tools/canon.py bits [MEMBER ...]   the bare numbers used on flag members: a
                                                                  table by struct and member; with MEMBERs, every
                                                                  bit of them, by who sets, clears and tests it

Changelog: first public release (2026-12-24). Earlier history is kept privately.
"""

import bisect
import collections
import difflib
import glob
import io
import itertools
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def _vendor():
    """RE2_TOOLCHAIN, or the repository's own vendor/ (what setup fills), or the nearest vendor/
    above the repository (a worktree sits deeper)."""
    if os.environ.get("RE2_TOOLCHAIN"):
        return os.environ["RE2_TOOLCHAIN"]
    if os.path.isfile(os.path.join(ROOT, "vendor", "sn64", "cc1n64.exe")):
        return os.path.join(ROOT, "vendor")
    d = ROOT
    while os.path.dirname(d) != d:
        d = os.path.dirname(d)
        if os.path.isfile(os.path.join(d, "vendor", "sn64", "cc1n64.exe")):
            return os.path.join(d, "vendor")
    return os.path.join(ROOT, "vendor")


VENDOR = _vendor()
CPP = os.path.join(VENDOR, "sn64", "cppn64.exe")  # SN64's own cpp (egcs's gave the same tokens)
CC1 = os.path.join(VENDOR, "sn64", "cc1n64.exe")  # SN64's cc1: gcc 2.8.1 SN32 build 4.0.0010
BIN = os.path.join(VENDOR, "mips64", "bin")
# the game's own .s for check and the permuter: egcs's gas 2.9.5, or a modern gas without it
AS_REF = os.environ.get("RE2_AS_REF") or next(
    (p for p in (os.path.join(VENDOR, "mips-binutils-egcs-2.9.5", "gas", "as-new.exe"),)
     if os.path.isfile(p)), os.path.join(BIN, "mips64-elf-as.exe"))
AS = os.path.join(BIN, "mips64-elf-as.exe")  # the C, after sn_fix: asn64 reproduced
LD = os.path.join(BIN, "mips64-elf-ld.exe")
ENEMY_SLOTS = (0x80161C70, 0x8016E800)  # where a room's first and second kind of enemy are loaded
NM = os.path.join(BIN, "mips64-elf-nm.exe")
OBJCOPY = os.path.join(BIN, "mips64-elf-objcopy.exe")
M2C = os.path.join(VENDOR, "m2c", "m2c.py")
CFLAGS = ["-quiet", "-O2", "-G0", "-mno-fix4300"]  # the 4300 fix is asn64's job (sn_fix)
CC1 = os.environ.get("RE2_CC1", CC1)  # a compiler measurement: another cc1
AS = os.environ.get("RE2_AS", AS)     # ... and another assembler, with its flags for C
ASFLAGS_C = os.environ["RE2_ASFLAGS"].split() if os.environ.get("RE2_ASFLAGS") else [
    "-EB", "-mabi=32", "-march=vr4300", "-mtune=vr4300", "-mips3", "-O1", "-G0"]
CFLAGS = os.environ["RE2_CFLAGS"].split() if os.environ.get("RE2_CFLAGS") else CFLAGS
if os.environ.get("RE2_CFLAGS_ADD"):  # a flag measurement: extra cc1 flags, space-separated
    CFLAGS = CFLAGS + os.environ["RE2_CFLAGS_ADD"].split()
# The game's code is SN64; libultra (boot's objects named in toolchains.txt) is KMC GCC 2.7.2 with
# KMC's own gas.
TOOLCHAINS = {
    "sn64": {"cc1": CC1, "cflags": CFLAGS, "as": AS, "asflags": ASFLAGS_C, "snfix": True,
             "cpp": ["-idirafter", os.path.join(ROOT, "lib", "ultralib", "include"), "-idirafter", os.path.join(VENDOR, "m2c")],
             "cppexe": CPP},
    "kmc": {"cc1": os.path.join(VENDOR, "kmc-build", "cc1.exe"), "cppexe": CPP,
            "cflags": ["-quiet", "-O3", "-G0", "-mgp32", "-mfp32", "-funsigned-char", "-mips3"],
            "as": os.path.join(VENDOR, "mips-binutils-2.6", "gas", "as-kmc.exe"),
            "asflags": ["-EB", "-mips3", "-G0"], "snfix": False,
            # KMC's driver defines the two types for its cpp (mips.h CPP_SPEC, !mlong64)
            # cppn64 predefines __mips 3; the game's va_arg is stdarg.h's `__mips<3` branch (xprintf)
            "cpp": ["-U__mips", "-D__SIZE_TYPE__=unsigned int", "-D__PTRDIFF_TYPE__=int", "-D__MIPSEB__", "-D_FINALROM", "-DBUILD_VERSION=VERSION_D", "-DINCLUDE_ASM_USE_MACRO_INC=0"] +
                   [a for d in ("include", "include/PR", "include/compiler/gcc", "src/gu", "src/libc")
                    for a in ("-I", os.path.join(ROOT, "lib", "ultralib", *d.split("/")))]},
}
# SN's C++ compiler: the source is compiled as C++, wrapped in extern "C" (cc1 below)
TOOLCHAINS["snpp"] = {**TOOLCHAINS["sn64"], "cc1": os.path.join(VENDOR, "sn64", "cc1pln64.exe"), "cxx": True,
                      "cpp": [*TOOLCHAINS["sn64"]["cpp"], "-D__cplusplus=1"]}
# a library built with SN64: its uninitialised globals are in .bss, not after the file's data (MusyX)
TOOLCHAINS["snlib"] = {**TOOLCHAINS["sn64"], "lib": True}
# an overlay's file: its .bss is in the ROM, after its .data (toolchain_for)
TOOLCHAINS["sn64_ovl"] = {**TOOLCHAINS["sn64"], "rombss": True}
TOOLCHAINS["snpp_ovl"] = {**TOOLCHAINS["snpp"], "rombss": True}
# the game's zlib ("1.0", built from 1.0.4's source with its differences marked): SN64, MAX_WBITS 14
TOOLCHAINS["zlib"] = {**TOOLCHAINS["sn64"], "cpp": ["-DMAX_WBITS=14", "-I", os.path.join(ROOT, "include", "zlib_game"),
                                                    "-I", os.path.join(ROOT, "lib", "zlib"),
                                                    "-I", os.path.join(ROOT, "include", "libc"),
                                                    "-idirafter", os.path.join(ROOT, "lib", "ultralib", "include")]}
# a C++ file that includes zlib.h
TOOLCHAINS["snpp_zlib"] = {**TOOLCHAINS["snpp"], "cpp": [*TOOLCHAINS["zlib"]["cpp"], "-D__cplusplus=1"]}
# zlib's zutil.c: -O1, zlib's own Makefile -O (zcalloc's mult stays below the prologue, as in the game)
TOOLCHAINS["zutil"] = {**TOOLCHAINS["zlib"], "cflags": ["-quiet", "-O1", "-G0", "-mno-fix4300"]}
# KMC with gas -O00: delay slots left unfilled (snd_gsm_slot's epilogue)
TOOLCHAINS["kmc_g"] = {**TOOLCHAINS["kmc"], "asflags": TOOLCHAINS["kmc"]["asflags"] + ["-O00"]}
# libultra built for development, not the ROM target: no _FINALROM (exceptasm's __osCauseTable_pt
# and its debugger words are in this game's boot)
TOOLCHAINS["kmc_dev"] = {**TOOLCHAINS["kmc"], "cpp": [a for a in TOOLCHAINS["kmc"]["cpp"] if a != "-D_FINALROM"]}
# libgcc's own compiler: a GCC snapshot from before 11 July 1997, rebuilt as 2.8.1 with
# one ChangeLog entry undone; gas -g does not move an instruction into a delay slot
TOOLCHAINS["libgcc"] = {"cc1": os.path.join(VENDOR, "gcc-libgcc", "cc1.exe"), "cppexe": CPP,
                        "cflags": ["-quiet", "-O2", "-mips2", "-mcpu=r4300", "-G0", "-mno-split-addresses"],
                        "as": os.path.join(VENDOR, "binutils-2.8.1", "gas", "as-281.exe"),
                        "asflags": ["-EB", "-mips3", "-mcpu=4300", "-g"], "snfix": False, "cpp": []}
ADDR_NAME = re.compile(r"^(?:func|D|jtbl|L|B|RO|sub)_([0-9A-Fa-f]{8})(?:_\w+)?$")
FLAGS = 0x00004000 | 0x08000000 if os.name == "nt" else 0  # below-normal priority, no window
# m2c's macros for a draft (M2C_UNK, M2C_FIELD): its own header, when vendor/m2c is there
PRELUDE = '#include "common.h"\n' + ('#include "m2c_macros.h"\n' if os.path.isfile(os.path.join(VENDOR, "m2c", "m2c_macros.h")) else "")


def with_prelude(csrc):
    """The prelude, unless the source has its own: common.h, ultralib's headers (a kmc file starts
    with ultra_names.h), or a preprocessed context (a permuter output's source.c)."""
    own = ("common.h", "ultra_names.h", "typedef signed char s8;")
    return csrc if any(k in csrc for k in own) else PRELUDE + csrc


def lf(path):
    """cppn64's output with LF line ends (it writes CRLF; KMC's MSYS2 cc1 reads the \\r as text)."""
    with open(path, "rb") as f:
        data = f.read()
    if b"\r\n" in data:
        with open(path, "wb") as f:
            f.write(data.replace(b"\r\n", b"\n"))


def open(file, mode="r", *args, **kw):  # the sources are UTF-8, not Windows' code page
    if "b" not in mode and len(args) < 2:
        kw.setdefault("encoding", "utf-8")
        kw.setdefault("errors", "surrogateescape")
    return io.open(file, mode, *args, **kw)


def run(cmd, cwd=None):
    p = subprocess.run(cmd, cwd=cwd, capture_output=True, encoding="utf-8", errors="replace", creationflags=FLAGS)
    return p.returncode, p.stdout, p.stderr


C_EXT = (".c", ".cpp")  # a C source, a C++ one


def stem_of(path):
    """A source file's name without its folder and its ending."""
    return os.path.splitext(os.path.basename(path))[0]


def c_file(stem):
    """The path of src/STEM.cpp if there is one, else of src/STEM.c."""
    p = os.path.join(ROOT, "src", stem + ".cpp")
    return p if os.path.exists(p) else p[:-2]


def toolchain_for(stem):
    """The toolchain a source file is built with: toolchains.txt names the files that are not SN64
    (boot's libultra objects are KMC GCC 2.7.2). An env override (RE2_CC1,
    RE2_CFLAGS, RE2_AS, RE2_ASFLAGS) is a measurement and applies to every file."""
    global _TC_MAP
    if os.environ.get("RE2_TOOLCHAIN_ALL"):  # a measurement: every file with this one
        return TOOLCHAINS[os.environ["RE2_TOOLCHAIN_ALL"]]
    if os.environ.get("RE2_CC1") or os.environ.get("RE2_CFLAGS"):
        return TOOLCHAINS["sn64"]
    if _TC_MAP is None:
        names = {}  # filled first: build's threads read _TC_MAP as soon as it is not None
        p = os.path.join(ROOT, "toolchains.txt")
        if os.path.exists(p):
            with open(p) as f:
                for ln in f:
                    w = ln.split("#")[0].split()
                    if len(w) == 2:
                        names[w[0]] = w[1]
        _TC_MAP = names
    name = _TC_MAP.get(stem) or ("snpp" if c_file(stem).endswith(".cpp") else "sn64")
    if name + "_ovl" in TOOLCHAINS and segment_of(stem) not in ("boot", "ovl001", "ovl002"):
        name += "_ovl"
    return TOOLCHAINS[name]


_TC_MAP = None


def game_letters(path):
    """A preprocessed file's _("...", "...") into an initializer of the game's own letters (charmap.txt), the strings
    end to end (_CONFIG and _ENDING: from those sheets); _offsets(NAME) into where each string of the array NAME starts."""
    with open(path, "rb") as f:
        text = f.read()
    if not re.search(rb"(?<!\w)_(?:offsets|[A-Z]+)?\(", text):
        return
    import re2_rom
    text, starts = text.decode("utf-8"), {}
    string = r'"(?:\\.|[^"\\])*"'

    def letters(m):
        out, at = bytearray(), []
        for one in re.findall(rf"(?:{string}\s*)+", re.sub(r"(?m)^#.*\n", "", m.group(4))):
            at.append(len(out))
            out += re2_rom.game_bytes("".join(x[1:-1] for x in re.findall(string, one)).replace("\\n", "\n").replace('\\"', '"'),
                                      m.group(3))
        starts[m.group(1)] = at
        return m.group(1) + m.group(2) + "{ " + ", ".join(map(str, out)) + " }"

    text = re.sub(rf'(\w+)(\[\w*\]\s*=\s*)_([A-Z]*)\(((?:\s|,|#[^\n]*\n|{string})*)\)', letters, text)
    text = re.sub(r"(?<!\w)_offsets\((\w+)\)", lambda m: ", ".join(map(str, starts[m.group(1)])), text)
    with open(path, "wb") as f:
        f.write(text.encode("utf-8"))


def to_shift_jis(path):
    """A preprocessed file's Japanese text, UTF-8 as the sources keep it, into the game's Shift-JIS."""
    with open(path, "rb") as f:
        b = f.read()
    if b.isascii():
        return
    try:
        s = b.decode("utf-8")
    except UnicodeDecodeError:  # done already: the permuter's base.c comes through here twice
        return
    out = bytearray()
    for c in s:
        e = c.encode("cp932")
        out += e + b"\\" if len(e) == 2 and e[1] == 0x5C else e
    with open(path, "wb") as f:
        f.write(out)


def cc1(ifile, sfile, cwd=None, tc=None):
    """cc1, then (SN64) its output rewritten the way SN's asn64 assembles it (sn_fix), and its local
    labels renamed $Lnn -> .Lnn (egcs's gas read `$L9` in an operand as a register)."""
    tc = tc or TOOLCHAINS["sn64"]
    game_letters(ifile if not cwd else os.path.join(cwd, ifile))
    to_shift_jis(ifile if not cwd else os.path.join(cwd, ifile))
    if tc.get("cxx"):  # C++: names unmangled (extern "C"), as the asm and the other objects call them
        ip = ifile if not cwd else os.path.join(cwd, ifile)
        with open(ip) as f:
            src = f.read()
        if not src.startswith('extern "C" {'):
            with open(ip, "w", newline="\n") as f:
                f.write('extern "C" {\n' + src + '\n}\n')
    rc, out, err = run([tc["cc1"], *tc["cflags"], ifile, "-o", sfile], cwd=cwd)
    if rc == 0 and os.path.exists(sfile if not cwd else os.path.join(cwd, sfile)):
        p = sfile if not cwd else os.path.join(cwd, sfile)
        with open(p) as f:
            s = f.read()
        if tc["snfix"]:
            s = re.sub(r"\$L(\d+)", r".L\1", s)
            if os.environ.get("RE2_SNFIX", "1") == "1":
                with open(ifile if not cwd else os.path.join(cwd, ifile), encoding="utf-8", errors="replace") as f:
                    defined = re.findall(C_NO_VALUE, f.read(), re.M)
                s = sn_fix(s, defined, tc.get("lib", False), tc.get("rombss", False), os.path.splitext(os.path.basename(ifile))[0])
        else:
            with open(ifile if not cwd else os.path.join(cwd, ifile), encoding="utf-8", errors="replace") as f:
                s = kmc_inline(s, re.findall(C_NO_VALUE, f.read(), re.M))
        with open(p, "w", newline="\n") as f:
            f.write(s)
    return rc, out, err


C_NO_VALUE = r"^(?!extern\b|typedef\b|return\b)[A-Za-z_][\w \t*(]*?[ \t*(](\w+)\)?[ \t]*(?:\[[^\];]*\][ \t]*)*(?:\([^;{}]*\)|__attribute__[^;{}]*)?;"
KMC_INCLUDE = re.compile(r'^\s*\.include\s+"(asm/[^"]+\.s)"\s*$')


def kmc_inline(s, defined=()):
    """A kmc file's INCLUDE_ASM'd asm, inlined for KMC's gas 2.6: it has no `.set push/pop`
    (include_asm.h's kmc form sets noat/noreorder itself) and does not strip the /* */ comment
    splat writes after `.set noat` in an included file."""
    out = []
    for ln in s.splitlines():
        if re.match(r"^\s*\.file\s", ln):  # gas 2.6 misreads a later mul.d with one present
            continue
        m = KMC_INCLUDE.match(ln)
        if m:
            with open(os.path.join(ROOT, m.group(1))) as f:
                out += [re.sub(r"/\*.*?\*/", "", x).rstrip() for x in f.read().splitlines()]
        else:
            out.append(ln)
    comm = r"^\s*\.comm\s+([\w.]+)\s*,\s*(\d+)\s*,\s*(\d+)"  # uninitialised variables, in the order the file defines them
    place = {nm: i for i, nm in enumerate(defined)}
    zero = sorted((m for m in (re.match(comm, ln) for ln in out) if m), key=lambda m: place.get(m.group(1), -1))
    own = {ln.split()[1] for ln in out if ln.split()[:1] == [".local"]}  # its statics: `.local x`, `.comm x,size,align`
    out = [ln for ln in out if not re.match(comm, ln) and ln.split()[:1] != [".local"]]
    for m in zero:
        out += bss_space(m.group(1), int(m.group(2)), glob=m.group(1) not in own, align=int(m.group(3)) if m.group(1) in own else 0)
    return "\n".join(out) + "\n"


# --- asn64, reproduced (after Turok 2's decomp: tools/sn_as.sh and tools/sn_li.py) -------------
SN_LI = re.compile(r"^(\s*)li\.([sd])\s+\$(\w+)\s*,\s*([^\s#]+)")
SN_MEM = re.compile(r"^(\s*)(lb|lbu|lh|lhu|lw|lwl|lwr|ld|sb|sh|sw|swl|swr|sd|lwc1|swc1|ldc1|sdc1|l\.s|s\.s|l\.d|s\.d)"
                    r"\s+(\$\w+)\s*,\s*([^\s(#]+)\((\$\w+)\)\s*(#.*)?$")
SN_DIV = re.compile(r"^(\s*)(div|divu|rem|remu)\s+(\$\w+)\s*,\s*(\$\w+)\s*,\s*(\$\w+)\s*(#.*)?$")


def _sn_mem(line):
    m = SN_MEM.match(line)
    if not m:
        return None
    ind, op, rt, off, base = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
    try:
        n = int(off, 0)
    except ValueError:
        n = None
    if n is not None:
        if -0x8000 <= n <= 0x7FFF:
            return None
        hi = ((n + 0x8000) >> 16) & 0xFFFF
        lo = n - (((n + 0x8000) >> 16) << 16)
        return [f"{ind}lui $at,0x{hi:X}", f"{ind}addu $at,{base},$at", f"{ind}{op} {rt},{lo}($at)"]
    if op.startswith("s"):
        return None
    if not re.match(r"^[A-Za-z_.$][\w.$]*([+-](0x[0-9A-Fa-f]+|\d+))?$", off):
        return None
    return [f"{ind}lui $at,%hi({off})", f"{ind}addu $at,$at,{base}", f"{ind}{op} {rt},%lo({off})($at)"]


def _sn_div(line, n, noreorder):
    m = SN_DIV.match(line)
    if not m:
        return None
    ind, op, rd, rs, rt = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
    unsigned = op.endswith("u")
    ok = f".Lsn_div{n}"
    out = [f"{ind}.set noreorder", f"{ind}.set noat"] if not noreorder else [f"{ind}.set noat"]
    out += [f"{ind}{'divu' if unsigned else 'div'} $0,{rs},{rt} # sn-macro", f"{ind}bnez {rt},{ok}a", f"{ind}nop",
            f"{ind}break 7", f"{ok}a:"]
    if not unsigned:
        out += [f"{ind}li $1,-1", f"{ind}bne {rt},$1,{ok}b", f"{ind}lui $1,0x8000",
                f"{ind}bne {rs},$1,{ok}b", f"{ind}nop", f"{ind}break 6", f"{ok}b:"]
    # back to reorder BEFORE the mflo/mfhi: a gas leaving noreorder right after an mflo pads two
    # nops for a HI/LO hazard it cannot rule out, and asn64 does not (gte_rot_trans_pers)
    out.append(f"{ind}.set at")
    if not noreorder:
        out.append(f"{ind}.set reorder")
    out.append(f"{ind}{'mfhi' if op.startswith('rem') else 'mflo'} {rd}")
    return out


def _words(line):
    """How many words gas makes of one instruction line: a `li` whose value needs lui+ori is 2."""
    f = line.replace(",", " ").split()
    if f[:1] == ["li"] and len(f) >= 3:
        try:
            v = int(f[2], 0) & 0xFFFFFFFF
        except ValueError:
            return 1
        if v <= 0xFFFF or v >= 0xFFFF8000 or (v & 0xFFFF) == 0:
            return 1
        return 2
    return 1


def bss_space(name, size, most=16, glob=False, align=0):
    """NAME's place in .bss: aligned to ALIGN, or to SIZE rounded up to a power of two, MOST at most."""
    if not align:
        align = 1
        while align < min(size, most):
            align *= 2
    return ["\t.section\t.bss", f"\t.align\t{align.bit_length() - 1}"] + ([f"\t.globl\t{name}"] if glob else []) + \
        [f"{name}:", f"\t.space\t{size}", "\t.text"]


def sn_fix(text, defined=(), lib=False, rombss=False, stem=""):
    """cc1's assembly as asn64 would assemble it, for a gas that adds and swaps nothing. DEFINED: the names of the C
    file's uninitialised variables, in its order. LIB: a library's object, its globals in .bss too. ROMBSS: an
    overlay's file, its .bss in the ROM after its .data. STEM: the source file's name, for a global constructor's."""
    text = re.sub(r"_GLOBAL_\.([ID])\.[\w.]+", rf"_GLOBAL_\1_{stem}", text)
    lines = text.replace("\r", "").split("\n")
    # cc1n64 -g's debug directives (.def, .begin/.bend, .loc, numbered .file) are asn64's; they
    # carry no code, and gas rejects them
    lines = [ln for ln in lines if not re.match(r"^\s*\.(def|begin|bend|loc|file\s+\d)\b", ln)]
    # .set push/pop (INCLUDE_ASM wraps the game's asm in them): after each pop, the restored mode
    # is written as a `#sn-mode` comment the passes below read like a .set (a real .set would make
    # gas flush hazards). Without it, a whole file read as noreorder after its first INCLUDE_ASM
    # and a divide macro lost its own noreorder (ovl001 0x80030ED0, 3 words)
    marked, mode, stack = [], "reorder", []
    for ln in lines:
        marked.append(ln)
        m = re.match(r"^\s*\.set\s+(push|pop|noreorder|reorder)\b", ln)
        if not m:
            continue
        if m.group(1) == "push":
            stack.append(mode)
        elif m.group(1) == "pop":
            mode = stack.pop() if stack else "reorder"
            marked.append(f"\t#sn-mode {mode}")
        else:
            mode = m.group(1)
    comm = r"^\s*\.(l?)comm\s+([\w.]+)\s*,\s*(\d+)"
    slots = [i for i, ln in enumerate(marked) if re.match(comm, ln)]
    place = {nm: i for i, nm in enumerate(defined)}
    for i, ln in zip(slots, sorted((marked[i] for i in slots), key=lambda x: place.get(re.match(comm, x).group(2), 0))):
        marked[i] = ln
    lines, zero, own = [], [], []  # the zero variables after all of the file's data, then an overlay's .bss
    for ln in marked:
        m = re.match(comm, ln)
        if not m:
            lines.append(ln)
            continue
        if rombss and m.group(1):
            own += bss_space(m.group(2), int(m.group(3)))
            continue
        if lib or m.group(1):  # not in the ROM: a file's own static, a library's global
            zero += bss_space(m.group(2), int(m.group(3)), 16 if m.group(1) else 8, not m.group(1))
            continue
        zero += ["\t.data", "\t.align\t2"] + ([] if m.group(1) else [f"\t.globl\t{m.group(2)}"]) + \
            [f"{m.group(2)}:", f"\t.space\t{m.group(3)}", "\t.previous"]
    lines += zero + (["\t.data", "\t.align\t4"] if own else []) + [ln.replace(".section\t.bss", ".data") for ln in own]
    # abs: cc1n64's abssi2 template negates the copy (`bgez $S,1f / move $D,$S / subu $D,$0,$D`);
    # the game's 42 abs sites all negate the source (`subu $D,$0,$S`, negu d,s), as asn64 gives
    for k in range(len(lines) - 2):
        m1 = re.match(r"^\s*bgez\s+(\$\w+),1f\s*$", lines[k])
        m2 = re.match(r"^\s*move\s+(\$\w+),(\$\w+)\s*$", lines[k + 1])
        m3 = re.match(r"^(\s*)subu(\s+)(\$\w+),\$0,(\$\w+)\s*$", lines[k + 2])
        if m1 and m2 and m3 and m2.group(2) == m1.group(1) and m3.group(3) == m3.group(4) == m2.group(1):
            lines[k + 2] = f"{m3.group(1)}subu{m3.group(2)}{m2.group(1)},$0,{m1.group(1)}"
    # move -> addu rd, rs, $0
    lines = [re.sub(r"^(\s+)move(\s+)([^,]+),([^,#]+)", r"\1addu\2\3,\4,$0", ln) for ln in lines]
    # a real nop cc1 leaves right before `.set noreorder` is dropped
    out, held = [], None
    for ln in lines:
        if held is not None:
            if not re.match(r"^\s*\.set\s+noreorder", ln):
                out.append(held)
            held = None
        if re.match(r"^\s*nop\s*$", ln):
            held = ln
            continue
        out.append(ln)
    if held is not None:
        out.append(held)
    # the c.cond -> bc1t/bc1f hazard: a bc1t/bc1f whose previous instruction is a compare gets a
    # nop right after the compare, labels or not (asn64 reads the instructions, not cc1's #nop
    # marks: ovl001 0x80041F9C's draft has a label between the two and no mark). This comes
    # before the delay-slot hoist below: asn64 makes `c.lt; nop; mult; bc1f; nop`
    lines, out, last = out, [], None
    for ln in lines:
        f = ln.split()
        if f and not f[0].startswith((".", "#")) and not f[0].endswith(":"):
            if re.match(r"^bc1[tf]l?$", f[0]) and last is not None and \
                    re.match(r"^c\.[a-z]+\.[sd]$", out[last].split()[0]):
                out.insert(last + 1, "\tnop")
            last = len(out)
        out.append(ln)
    # asn64 never leaves a multiply, an integer divide, mul.s/mul.d or mflo/mfhi in a delay slot
    # (the game: 0 of 6,300+; cc1 puts them there): it goes before the branch, the slot gets a nop
    lines, out, noreorder, i = out, [], False, 0
    while i < len(lines):
        ln = lines[i]
        if re.match(r"^\s*(\.set|#sn-mode)\s+noreorder", ln):
            noreorder = True
        elif re.match(r"^\s*(\.set|#sn-mode)\s+reorder", ln):
            noreorder = False
        f = ln.split()
        # any branch or `j`, an mfhi/mflo just before it or not: the game hoists one right after
        # an mflo (IJG jpeg_calc_output_dimensions, proven by snverify against asn64)
        if (noreorder and f and re.match(r"^(b\w*|j)$", f[0]) and i + 1 < len(lines)
                and lines[i + 1].split()[:1]
                and re.match(r"^(mult|multu|div|divu|dmult|dmultu|ddiv|ddivu|mul\.[sd]|mflo|mfhi)$",
                             lines[i + 1].split()[0])):
            # an mfhi/mflo among the two instructions before: gas, entering noreorder with that
            # hazard pending, would pad a nop asn64 does not, so the noreorder block starts before it
            reals = [j for j in range(len(out)) if out[j].split()[:1]
                     and not out[j].split()[0].startswith((".", "#")) and not out[j].split()[0].endswith(":")]
            hilo = [j for j in reals[-2:] if out[j].split()[0] in ("mfhi", "mflo")]
            sets = [j for j in range(len(out) - 1, max(-1, len(out) - 4), -1)
                    if re.match(r"^\s*\.set\s+(noreorder|nomacro)\b", out[j])]
            if hilo and sets and min(sets) > hilo[0]:
                moved = [out[j] for j in sorted(sets)]
                for j in sorted(sets, reverse=True):
                    del out[j]
                out[hilo[0]:hilo[0]] = moved
            # marked: the HI/LO hazard below is counted from where it was, in the slot (asn64)
            out += [lines[i + 1] + "\t#sn-hoisted", ln, "\tnop"]
            i += 2
            continue
        out.append(ln)
        i += 1
    # the VR4300 multiply erratum: a nop between mul.s/mul.d and a following multiply (reorder only)
    lines, out, noreorder, prev_mul = out, [], False, False
    for ln in lines:
        if re.match(r"^\s*(\.set|#sn-mode)\s+noreorder", ln):
            noreorder = True
        elif re.match(r"^\s*(\.set|#sn-mode)\s+reorder", ln):
            noreorder = False
        f = ln.split()
        if prev_mul and not noreorder and f and re.match(r"^(mul\.[sd]|mult|multu|dmult|dmultu)$", f[0]):
            out.append("\tnop")
        if f and not f[0].startswith(("#", ".")) and not f[0].endswith(":"):
            prev_mul = re.match(r"^mul\.[sd]$", f[0]) is not None
        out.append(ln)
    # macros: li.s/li.d, division, large offsets
    lines, out, n, ndiv, noreorder, pool = out, [], 0, 0, False, []
    for ln in lines:
        ndiv += 1
        if re.match(r"^\s*(\.set|#sn-mode)\s+noreorder", ln):
            noreorder = True
        elif re.match(r"^\s*(\.set|#sn-mode)\s+reorder", ln):
            noreorder = False
        # held literals go out where the section changes anyway: into cc1's own .rdata block (a
        # jump table: they come before it, as asn64 has them in code order), or after .end
        if pool and re.match(r"^\s*(\.rdata|\.section\s+\.r(o)?data)\b", ln):
            out.append(ln)
            out += pool
            pool = []
            continue
        if pool and re.match(r"^\s*\.end\b", ln):
            out.append(ln)
            out += ["\t.rdata"] + pool + ["\t.text"]
            pool = []
            continue
        exp = _sn_div(ln, ndiv, noreorder) or _sn_mem(ln)
        if exp:
            out += exp
            continue
        m = SN_LI.match(ln)
        if not m:
            out.append(ln)
            continue
        ind, kind, reg, value = m.groups()
        if reg.startswith("f"):
            # the literal is held, not emitted here: switching sections mid-code makes gas flush
            # pending hazards with nops (2 after an mflo in ovl001 0x80042E10's draft), and asn64
            # does not. It goes to .rdata, asn64's section for literals and jump tables alike
            n += 1
            lab = f".Lsn_lit{n}"
            if kind == "d":
                pool += ["\t.align 3", f"{lab}:", f"\t.double {value}"]
                out += [f"\tlui $at,%hi({lab})", f"\tldc1 ${reg},%lo({lab})($at)"]
            else:
                pool += ["\t.align 2", f"{lab}:", f"\t.float {value}"]
                out += [f"\tlui $at,%hi({lab})", f"\tlwc1 ${reg},%lo({lab})($at)"]
        elif kind == "s":
            import struct as _st
            bits = _st.unpack(">I", _st.pack(">f", float(value)))[0]
            out.append(f"{ind}li ${reg},0x{bits:08X}")
        else:
            out.append(ln)
    # the HI/LO hazard, counted on the expanded instructions (a li.s is two): an mfhi/mflo needs
    # two instructions before the next multiply, divide or mthi/mtlo; asn64 puts the nops right
    # before that instruction, or before its branch when it sits in a delay slot
    # (gte_rot_trans_pers shows the count is after expansion)
    # The window never crosses a function boundary (.ent/.end) or included asm: in a whole file,
    # a function ending in mflo padded the next one's divide (ovl001 0x80030ED0, 3 words)
    lines, out = out, []
    real, barrier = [], set()
    for k, ln in enumerate(lines):
        f = ln.split()
        if f and (f[0] in (".ent", ".end", ".include", "#APP", "#NO_APP")):
            barrier.add(len(real))
        elif f and not f[0].startswith(("#", ".")) and not f[0].endswith(":"):
            real.append(k)
    pad = {}
    for n, k in enumerate(real):
        op = lines[k].split()[0]
        if any(b > n - 2 and b <= n for b in barrier):  # a boundary within the window: start over
            lo = max(b for b in barrier if b <= n)
        else:
            lo = 0
        # not a divide asn64's own div macro made (ovl001 0x80042E10: mflo then the macro's div,
        # no nops), only one written in the source (boot 0x80006100: mfhi, nop, j, mult)
        if re.match(r"^(mult|multu|div|divu|dmult|dmultu|ddiv|ddivu|mthi|mtlo)$", op) and \
                "sn-hoisted" in lines[k]:
            # hoisted out of a delay slot: asn64 counted it in the slot, after its branch, so only
            # the instruction now right before it is in the window, with the branch between
            if n - 1 >= lo and re.match(r"^(mfhi|mflo)$", lines[real[n - 1]].split()[0]):
                pad[k] = max(pad.get(k, 0), 1)
        elif re.match(r"^(mult|multu|div|divu|dmult|dmultu|ddiv|ddivu|mthi|mtlo)$", op) and \
                "sn-macro" not in lines[k]:
            for back in (1, 2):
                if n - back >= lo and re.match(r"^(mfhi|mflo)$", lines[real[n - back]].split()[0]):
                    # the distance in WORDS: a `li` gas expands to lui+ori counts 2 (ovl035
                    # 0x801644C4: mflo; li 0xAAAAAAAB; multu - no nop in the game or in asn64)
                    between = sum(_words(lines[real[j]]) for j in range(n - back + 1, n))
                    need = max(0, 2 - between)
                    if need:
                        at = k
                        if n >= 1 and re.match(r"^(b\w*|j|jal|jr|jalr)$", lines[real[n - 1]].split()[0]):
                            at = real[n - 1]  # in a delay slot: the nops go before the branch
                        pad[at] = max(pad.get(at, 0), need)
                    break
    for k, ln in enumerate(lines):
        out += ["\tnop"] * pad.get(k, 0)
        out.append(ln)
    if pool:
        out += ["\t.rdata"] + pool + ["\t.text"]
    # asn64's .rdata is the ELF .rodata the linker script collects (splat's re2.ld names .rodata)
    out = ["\t.section .rodata" if re.match(r"^\s*\.rdata\s*$", ln) else ln for ln in out]
    return "\n".join(out) + "\n"


def function_info(sfile):
    """(name, size, offset in code.bin, vram) from a splat function .s, or None for data."""
    sizes = {}
    name = off = vram = None
    with open(sfile) as f:
        for line in f:
            m = re.match(r"nonmatching (\S+?),\s*0x([0-9A-Fa-f]+)", line)
            if m:
                sizes[m.group(1)] = int(m.group(2), 16)
            elif line.startswith("glabel ") and name is None:
                name = line.split()[1]
            elif name is not None and off is None:  # the function's first instruction
                m = re.match(r"\s*/\* ([0-9A-F]+) ([0-9A-F]{8}) [0-9A-F]{8} \*/", line)
                if m:
                    off, vram = int(m.group(1), 16), int(m.group(2), 16)
    if name is None or off is None or name not in sizes:
        return None
    return name, sizes[name], off, vram


def game_bytes(off, size):
    with open(os.path.join(ROOT, "baserom", "code.bin"), "rb") as f:
        f.seek(off)
        return f.read(size)


_NAMED = None


def named_symbols():
    """{name: address} from symbol_addrs.txt, undefined_syms.txt and splat's undefined_syms_auto.txt
    (names that are not addresses)."""
    global _NAMED
    if _NAMED is None:
        names = {}  # filled first, as toolchain_for: m2c's threads read _NAMED as soon as it is not None
        for fn in ("symbol_addrs.txt", "symbol_addrs_ida.txt", "undefined_syms_auto.txt", "undefined_syms.txt"):
            p = os.path.join(ROOT, fn)
            if os.path.exists(p):
                with open(p) as f:
                    for m in re.finditer(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", f.read(), re.M):
                        names[m.group(1)] = int(m.group(2), 16)
        _NAMED = names
    return _NAMED


def link(obj, func, vram, ro, work, tag):
    """The linked .text bytes and the function's address in it, or an error string."""
    rc, out, err = run([NM, "-u", obj])
    defs = []
    for line in out.split():
        if line in ("U",):
            continue
        m = ADDR_NAME.match(line)
        if not m:
            # a name with no address in it: its address from the hand symbol files (libgcc's
            # __divdi3 is 0x800106C0), else the function's own (KMC's old gas keeps every `.extern`
            # cc1 writes, used or not; an unused one must only be in jal range)
            addr = named_symbols().get(line, vram)
            defs.append(f"--defsym={line}=0x{addr:08X}")
            continue
        defs.append(f"--defsym={line}=0x{m.group(1)}")
    script = os.path.join(work, f"link{tag}.ld")
    with open(script, "w") as f:
        f.write("SECTIONS {\n"
                f"  .text 0x{vram:08X} : SUBALIGN(4) {{ *(.text) }}\n"
                f"  .rodata 0x{ro:08X} : {{ *(.rodata) *(.rdata) }}\n"
                f"  .data 0x{ro + 0x40000:08X} : {{ *(.data) *(.sdata) }}\n"
                f"  .bss 0x{ro + 0x80000:08X} : {{ *(.bss) *(.sbss) *(COMMON) }}\n"
                "  /DISCARD/ : { *(.reginfo) *(.mdebug) *(.comment) *(.pdr) *(.MIPS.abiflags)"
                " *(.gnu.attributes) }\n}\n")
    elf = os.path.join(work, f"f{tag}.elf")
    rc, out, err = run([LD, "-m", "elf32ebmip", "-T", script, "-e", f"0x{vram:08X}", "--no-warn-mismatch",
                        *defs, obj, "-o", elf])
    if rc:
        return "link: " + (err.strip().splitlines() or ["?"])[-1][:200]
    rc, out, err = run([NM, "-S", elf])
    addr = fsize = None
    for line in out.splitlines():
        parts = line.split()
        if parts and parts[-1] == func:
            addr = int(parts[0], 16)
            fsize = int(parts[1], 16) if len(parts) == 4 else None
    if addr is None:
        return f"{func} not defined by the C"
    binf = os.path.join(work, f"f{tag}.bin")
    run([OBJCOPY, "-O", "binary", "-j", ".text", elf, binf])
    with open(binf, "rb") as f:
        return f.read(), addr, fsize


def isolate(csrc, func):
    """csrc with every function body but func's made a declaration (`{...}` -> `;`) and the
    INCLUDE_ASM/INCLUDE_RODATA lines dropped, so the object's sections hold func's constants
    alone. A body whose header is unclear (no `(`, an `=`) is kept."""
    spans, depth, top, i, n = [], 0, 0, 0, len(csrc)
    start, base, rep = None, 0, ";"
    while i < n:
        c = csrc[i]
        if c == "#" and not csrc[csrc.rfind("\n", 0, i) + 1:i].strip():  # a macro's `{` is no body
            while True:
                j = csrc.find("\n", i)
                j = n if j < 0 else j
                if csrc[j - 1] != "\\":
                    break
                i = j + 1
            i = j
            if depth == 0:
                top = min(j + 1, n)
            continue
        if csrc.startswith("//", i):
            i = csrc.find("\n", i)
            i = n if i < 0 else i
            continue
        if csrc.startswith("/*", i):
            i = csrc.find("*/", i + 2)
            i = n if i < 0 else i + 2
            continue
        if c in "\"'":
            j = i + 1
            while j < n and csrc[j] != c:
                j += 2 if csrc[j] == "\\" else 1
            i = j + 1
            continue
        if depth == 0 and c == "\n":
            line_start = csrc.rfind("\n", 0, i) + 1
            if csrc[line_start:i].lstrip().startswith("#"):
                top = i + 1
        elif depth == 0 and c == ";":
            top = i + 1
        elif c == "{":
            if depth == 0:
                hdr = re.sub(r"/\*.*?\*/|//[^\n]*", "", csrc[top:i], flags=re.S)  # a comment's "x (y)"
                names = re.findall(r"([A-Za-z_]\w*)\s*\(", hdr)
                is_func = "(" in hdr and "=" not in hdr and names and names[0] != "__attribute__" \
                    and not re.search(r"\binline\b", hdr)  # an inline helper's body is needed where it is used
                start, rep = (i if is_func and names[0] != func else None), ";"
                # a K&R head's `;`s moved top past its name: read back from the last body
                kr = None if "(" in hdr else re.search(r"\b(\w+)\s*\(\s*\w+(?:\s*,\s*\w+)*\s*\)\s*(?:[^;{}()]+;\s*)+$",
                                                       csrc[base:i])
                if kr and kr.group(1) != func and not re.search(r"\binline\b", csrc[base:base + kr.start(1)]):
                    start, rep = base + kr.end(1), "();"
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                if start is not None:
                    spans.append((start, i + 1, rep))
                start, top, base = None, i + 1, i + 1
        i += 1
    out, at = [], 0
    for a, b, r in spans:
        out += [csrc[at:a], r]
        at = b
    out.append(csrc[at:])
    iso = re.sub(r"^\s*INCLUDE_(?:ASM|RODATA)\(.*\);\s*$", "", "".join(out), flags=re.M)
    # a one-line variable definition the function never names emits bytes the function does not
    # own (boot_main.cpp's build string): it becomes a declaration (a static one goes)
    defn = re.compile(r"^((?:static\s+)?(?:const\s+)?[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?)"
                      r"\s*=[^;{]*;[ \t]*$", re.M)
    code = re.sub(r"/\*.*?\*/|//[^\n]*", "", iso, flags=re.S)  # a name in a comment is no use
    for m in list(defn.finditer(iso))[::-1]:
        if len(re.findall(rf"\b{re.escape(m.group(2))}\b", code)) > 1:
            continue
        decl = "" if m.group(1).lstrip().startswith("static") else f"extern {m.group(1)};"
        iso = iso[:m.start()] + decl + iso[m.end():]
    return iso


def check_source(func, csrc, sfile, work):
    """('MATCH'|'DIFF'|'ERROR', detail, differing words) for one function's C: compiled with the
    other functions as declarations first (isolate), the whole file if that does not compile."""
    iso = isolate(csrc, func)
    if iso != csrc:
        r = check_source_as_is(func, iso, sfile, work)
        if r[0] != "ERROR":
            return r
    return check_source_as_is(func, csrc, sfile, work)


def check_source_as_is(func, csrc, sfile, work):
    """('MATCH'|'DIFF'|'ERROR', detail, differing words) for one function's C."""
    info = function_info(sfile)
    if info is None:
        return "ERROR", "no function in .s", -1
    name, size, off, vram = info
    want = game_bytes(off, size)
    cfile = os.path.join(work, "f.c")
    with open(cfile, "w", newline="\n") as f:
        f.write(csrc)
    ifile, sout, obj = (os.path.join(work, n) for n in ("f.i", "f.s", "f.o"))
    tc = toolchain_for(os.path.basename(os.path.dirname(sfile)))  # the function's source file's
    extra = ["-I", os.environ["RE2_INCLUDE"]] if os.environ.get("RE2_INCLUDE") else []
    # NON_MATCHING: a parked function's C is what is checked, never its INCLUDE_ASM
    rc, out, err = run([tc["cppexe"], *extra, *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
                        "-D__GNUC__=2", "-DNON_MATCHING", cfile, ifile])
    if rc:
        return "ERROR", "cpp: " + (err.strip().splitlines() or ["?"])[0][:200], -1
    lf(ifile)
    with open(ifile) as f:  # the game's own asm would "match" itself
        if re.search(rf'"{re.escape(func)}"\s*"\.s', f.read()):  # INCLUDE_ASM's "FOLDER" "/" "NAME" ".s"
            return "ERROR", f"{func} is INCLUDE_ASM here: no C to check", -1
    rc, out, err = cc1(ifile, sout, tc=tc)
    if rc or not os.path.exists(sout):
        lines = [re.sub(r"^.*?f\.[ci]:", "", x) for x in err.strip().splitlines()
                 if "In function" not in x and "In file included from" not in x and not x.startswith(" ")]
        lines = [x for x in lines if "warning:" not in x and "At top level" not in x] or lines
        return "ERROR", "cc1: " + (lines or ["?"])[0][:200], -1
    rc, out, err = run([tc["as"], *tc["asflags"], "-I", ROOT, sout, "-o", obj])
    if rc:
        return "ERROR", "as: " + (err.strip().splitlines() or ["?"])[-1][:200], -1
    # two rodata addresses that differ in BOTH halves (at 0x9x000000 a jump table's low
    # half was 0 in both links, so it was never seen to move and the game's nonzero half read as
    # a difference)
    a = link(obj, func, vram, 0x90001230, work, "a")
    b = link(obj, func, vram, 0x91004560, work, "b")
    if isinstance(a, str):
        return "ERROR", a, -1
    (ta, addr, fsize), (tb, _, _) = a, b
    if addr != vram:  # not the first function in the C: move the text so it lands at its address
        base = vram - (addr - vram)
        a = link(obj, func, base, 0x90001230, work, "a")
        b = link(obj, func, base, 0x91004560, work, "b")
        if isinstance(a, str):
            return "ERROR", a, -1
        (ta, addr, fsize), (tb, _, _) = a, b
        if addr != vram:
            return "DIFF", f"{func} could not be placed at its address", -1
        ta, tb = ta[vram - base:], tb[vram - base:]
    got_a = ta[addr - vram:addr - vram + size]
    got_b = tb[addr - vram:addr - vram + size]
    if fsize is None:  # no .size: the function runs to the next nonzero-free end of .text
        fsize = len(ta.rstrip(b"\0")) - (addr - vram)
        fsize = max(size, (fsize + 3) & ~3) if fsize > size else fsize
    if fsize != size:
        if os.environ.get("RE2_DIFF"):
            show_diff(sfile, os.path.join(work, "fa.elf"), vram,
                      {o // 4 for o in range(0, size, 4) if want[o:o + 4] != got_a[o:o + 4]})
        near = f", aligned {aligned_distance(*diff_rows(sfile, work, vram))}" if os.environ.get("RE2_ALIGN") else ""
        return "DIFF", f"size 0x{fsize:X}, the game's 0x{size:X}{near}", max(1, abs(fsize - size) // 4)
    # the game's .s linked as the C's first link: its references into its own rodata/data are the
    # addresses the C's must be, so the offset into the block is compared too
    ref = asm_linked(sfile, func, vram, work)
    ref_text = None if isinstance(ref, str) or os.environ.get("RE2_CHECK_LOOSE") else ref[1]
    diff, bad = 0, set()
    own = None  # what the linked C defines, by name; read at the first reference that needs it

    def by_name(o, x):
        nonlocal own
        if own is None:
            game = diff_rows(sfile, work, vram)[0]
            _, out, _ = run([os.path.join(BIN, "mips64-elf-nm.exe"), os.path.join(work, "fa.elf")])
            own = game, *({m.group(3): int(m.group(1), 16) & 0xFFFFFFFF
                           for m in re.finditer(rf"^([0-9a-f]+) ([{kind}]) (\w[\w.]*)$", out, re.M)}
                          for kind in ("DdRrBbGgSs", "Tt"))
        m = re.search(r"%(hi|lo)\((\w+)(?: ([+-]) (0x[0-9A-Fa-f]+|\d+))?\)", own[0][o // 4]) if o // 4 < len(own[0]) else None
        if not m or m.group(2) not in own[1]:
            return False
        v = own[1][m.group(2)] + (int(m.group(4), 0) * (-1 if m.group(3) == "-" else 1) if m.group(4) else 0)
        return ((v + 0x8000 >> 16 if m.group(1) == "hi" else v) & 0xFFFF).to_bytes(2, "big") == x[2:]

    def by_place(o, x):
        """The game's address there, in the C's link: the variable of the C that holds it in the last build."""
        by_name(o, x)  # reads own
        m = re.search(r"%(hi|lo)\((\w+)(?: ([+-]) (0x[0-9A-Fa-f]+|\d+))?\)", own[0][o // 4]) if o // 4 < len(own[0]) else None
        if not m:
            return False
        where = game_places()
        v = where.get(m.group(2))
        if v is None:
            at = re.match(r"(?:D|jtbl)_([0-9A-F]{8})", m.group(2))
            v = int(at.group(1), 16) if at else None
        if v is None:
            return False
        v += int(m.group(4), 0) * (-1 if m.group(3) == "-" else 1) if m.group(4) else 0
        # a constant of its own: the same bytes (a string's text, a jump table's first entries, a float); a lui's
        # is judged by the low half that goes with it
        low = o
        if m.group(1) == "hi":
            low = next((k * 4 for k in range(o // 4 + 1, len(own[0])) if f"%lo({m.group(2)}" in own[0][k]), None)
            if low is None or low + 4 > len(got_a):
                low = o
        if low != o or m.group(1) == "lo":
            ro = sections_of(os.path.join(work, "fa.elf"), work).get(".rodata", b"")
            k = int.from_bytes(got_a[low + 2:low + 4], "big") - 0x1230 & 0xFFFF
            text = b""
            if k < len(ro):
                op = own[0][low // 4].split(" ")[0]
                text = ro[k:k + 4] if op == "lwc1" else ro[k:k + 8] if op == "ldc1" else \
                    ro[k:k + 16] if m.group(2).startswith("jtbl_") else ro[k:].split(b"\0")[0] + b"\0"
                if len(text) == 1:  # a local's initialiser that starts with a zero
                    text = ro[k:k + 8]
            if len(text) > 1 and game_bytes(off + v - vram, len(text)) == text:
                return True
        under = []
        for n, a in own[1].items():
            # a static's number (`retrace.4`) changes with the statics before it: every one of that name
            at = where.get(re.sub(r"\d+$", "", n), []) if re.search(r"\.\d+$", n) else [where.get(n, 1 << 32)]
            under += [(g, a) for g in at if g <= v]
        if not under:
            return False
        top = max(under)  # the C's variable at or before that address, and the next one in the C's link
        after = [a for a in own[1].values() if a > top[1]]
        v = top[1] + v - top[0]
        if after and v >= min(after):
            return False
        return ((v + 0x8000 >> 16 if m.group(1) == "hi" else v) & 0xFFFF).to_bytes(2, "big") == x[2:]
    for o in range(0, size, 4):
        w, x, y = want[o:o + 4], got_a[o:o + 4], got_b[o:o + 4]
        if w == x:
            continue
        if w[0] >> 2 == x[0] >> 2 == 3:  # jal: the C's own copy of the function the game calls there
            by_name(o, x)
            to = own[2].get(own[0][o // 4].split(" ")[-1]) if o // 4 < len(own[0]) else None
            if to is not None and to >> 2 & 0x3FFFFFF == int.from_bytes(x, "big") & 0x3FFFFFF:
                continue
        if x != y and w[:2] == x[:2]:  # the C's own rodata/data address, a lui's or a low half
            if ref_text is None or ref_text[o:o + 4] == x or by_name(o, x) or by_place(o, x):
                continue
        diff += 1
        bad.add(o // 4)
    if os.environ.get("RE2_DIFF"):
        show_diff(sfile, os.path.join(work, "fa.elf"), vram, bad)
    if diff:
        near = f", aligned {aligned_distance(*diff_rows(sfile, work, vram))}" if os.environ.get("RE2_ALIGN") else ""
        return "DIFF", f"{diff} of {size // 4} words{near}", diff
    # the function's own constants (splat moved them into its .s): the C must emit the same bytes
    if isinstance(ref, str):
        return "ERROR", ref, -1
    want_ro = ref[0]
    got_ro = sections_of(os.path.join(work, "fa.elf"), work)
    for sect in (".rodata", ".data", ".bss"):
        # trailing zero padding is the file's layout (the full build checks it), not the function's
        w_ro, g_ro = want_ro.get(sect, b""), got_ro.get(sect, b"")
        g_ro += b"\0" * (-len(g_ro) % 4)  # a string's last word, padded as the game's block is
        while w_ro[-4:] == b"\0\0\0\0" and len(w_ro) > len(g_ro):
            w_ro = w_ro[:-4]
        while g_ro[-4:] == b"\0\0\0\0" and len(g_ro) > len(w_ro):
            g_ro = g_ro[:-4]
        if sect in (".data", ".bss") and not w_ro:
            continue
        if w_ro != g_ro:
            w, g = len(want_ro.get(sect, b"")), len(got_ro.get(sect, b""))
            if sect == ".rodata" and w != g and not refs_left(sfile):
                return "MATCH", "the code; the build compares its constants with the file's", 0
            return "DIFF", f"{sect}: the C's {g} bytes are not the function's {w}", 1
    return "MATCH", "", 0


def refs_left(sfile):
    """Whether the C file of a function's .s still includes pieces of rodata from asm/."""
    p = c_file(os.path.basename(os.path.dirname(sfile)))
    if not os.path.exists(p):
        return True
    with open(p, encoding="utf-8") as f:
        return "INCLUDE_RODATA" in f.read()


_PLACES = None


def game_places():
    """{name: address} of the last build's symbols, and the name lists' (a name the build no longer has)."""
    global _PLACES
    if _PLACES is None:
        _PLACES = {n: a & 0xFFFFFFFF for n, a in named_symbols().items()}
        elf = os.path.join(ROOT, "build", "re2.elf")
        if os.path.exists(elf):
            _, out, _ = run([NM, elf])
            for a, n in re.findall(r"^([0-9a-f]+) \w (\w[\w.]*)$", out, re.M):
                a = int(a, 16) & 0xFFFFFFFF
                _PLACES[n] = a
                if re.search(r"\.\d+$", n):
                    _PLACES.setdefault(re.sub(r"\d+$", "", n), []).append(a)
    return _PLACES


def aligned_distance(game, mine):
    """How many instructions differ once the two lists are matched as mnemonic + registers:
    a missing word counts once, not every word after it. Offsets and constants are not compared."""
    import difflib
    names = {"li": "addiu", "move": "addu", "beqz": "beq", "bnez": "bne", "b": "beq"}

    def key(s):
        s = s.replace("$", "").replace("fp", "s8")
        if s.startswith("sll zero"):
            return "nop "
        op = s.split()[0]
        regs = re.findall(r"\b(?:v[01]|a[0-3]|t\d|s\d|ra|sp|f\d+)\b", s)
        return names.get(op, op) + " " + ",".join(regs)
    ends = [i + 2 for i, x in enumerate(mine) if x.startswith("jr ra")]  # the C file's next function is not ours
    if ends:
        mine = mine[:min(ends, key=lambda n: abs(n - len(game)))]
    a, b = [key(x) for x in game if x], [key(x) for x in mine if x]
    ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in ops if tag != "equal")


def diff_rows(sfile, work, vram):
    """(the game's instructions, the C's): the .s beside objdump of the linked C in the work folder."""
    game = []
    with open(sfile) as f:
        inside = False
        for line in f:
            if line.startswith("glabel "):
                inside = True
            elif line.startswith("endlabel "):
                break
            m = INS.match(line) if inside else None
            if m:
                game.append(f"{m.group(2)} {m.group(3)}".strip())
    rc, out, err = run([os.path.join(BIN, "mips64-elf-objdump.exe"), "-d", "-z", "-M", "no-aliases",
                        "--no-show-raw-insn", "-j", ".text", os.path.join(work, "fa.elf")])
    mine = []
    for ln in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(.*)$", ln)
        if m and int(m.group(1), 16) >= vram:
            mine.append(re.sub(r"\s+", " ", re.sub(r"<.*>", "", m.group(2))).strip())
    return game, mine


def show_diff(sfile, elf, vram, bad=()):
    """The game's instructions beside the C's, one per line, then their aligned distance."""
    game, mine = diff_rows(sfile, os.path.dirname(elf), vram)
    for i in range(max(len(game), len(mine))):
        g = game[i] if i < len(game) else ""
        c = mine[i] if i < len(mine) else ""
        # marked from the words, as check counts them (comparing mnemonics missed a
        # register-only difference)
        mark = "*" if i in bad else " "
        print(f"{mark} {i * 4:4X}  {g[:44]:<44}  {c[:44]}")
    print(f"aligned distance {aligned_distance(game, mine)}")


def sweep(func, genfile, jobs=3, top=15, pick=None):
    """Every variant of FUNC that GENFILE's gen() yields, checked and ranked by aligned distance
; with pick = (name, out), that variant's C written to out."""
    space = {"S": os.path.dirname(os.path.abspath(genfile)).replace("\\", "/")}
    with open(genfile, encoding="utf-8") as f:
        exec(compile(f.read(), genfile, "exec"), space)
    made = list(space["gen"]())
    if pick:
        found = [c for n, c in made if n == pick[0]]
        if len(found) != 1:
            sys.exit(f"canon sweep: {len(found)} variants named {pick[0]!r} of {len(made)}")
        with open(pick[1], "w", encoding="utf-8", newline="\n") as f:
            f.write(found[0])
        return 0
    os.environ["RE2_ALIGN"] = "1"
    sfile, seen, start = sfile_of(func), {}, time.time()
    for name, csrc in made:  # two edits that give the same text are one check
        seen.setdefault(csrc, []).append(name)

    def one(item):
        csrc, names = item
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, words = check_source(func, with_prelude(csrc), sfile, work)
        except SystemExit as e:
            status, detail = "ERROR", str(e)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        m = re.search(r"aligned (\d+)", detail)
        return (0 if status == "MATCH" else int(m.group(1)) if m else 99999), " = ".join(names), status, detail[:110]
    with ThreadPoolExecutor(jobs) as pool:
        ranked = sorted(pool.map(one, seen.items()))
    with open(os.path.join(ROOT, "build", f"sweep_{func}.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.writelines(f"{n}\t{name}\t{status}\t{detail}\n" for n, name, status, detail in ranked)
    print(f"canon sweep: {func}, {len(made)} variants ({len(seen)} different) in {time.time() - start:.0f} s")
    for n, name, status, detail in ranked[:top]:
        print(f"  {'' if n == 99999 else n:>5}  {name}  {status} {detail}")
    return 0 if ranked and ranked[0][2] == "MATCH" else 1


def sections_of(elf, work):
    out = {}
    for sect in (".rodata", ".data", ".bss"):
        p = os.path.join(work, "sect.bin")
        if os.path.exists(p):
            os.remove(p)
        # KMC's gas 2.6 writes .rodata as CONTENTS only; objcopy -O binary skips a non-ALLOC section
        run([OBJCOPY, "-O", "binary", "--set-section-flags", f"{sect}=alloc,load,contents", "-j", sect, elf, p])
        if os.path.exists(p):
            with open(p, "rb") as f:
                b = f.read()
            if b:
                out[sect] = b
    return out


def sections_of_asm(sfile, func, vram, work):
    """The rodata/data of the function's own .s, linked as the C is (the reference for the C's)."""
    r = asm_linked(sfile, func, vram, work)
    return r if isinstance(r, str) else r[0]


def asm_linked(sfile, func, vram, work):
    """(sections, text): the function's own .s linked as the C's first link is, its rodata/data and the
    function's text. In that text a reference into the .s's own rodata/data holds the address the C's
    must hold, low half included."""
    wrap = os.path.join(work, "asm.s")
    rel = os.path.relpath(sfile, ROOT).replace("\\", "/")
    with open(wrap, "w", newline="\n") as f:
        f.write('.include "include/labels.inc"\n.set noat\n.set noreorder\n.section .text\n'
                f'.include "{rel}"\n')
    obj = os.path.join(work, "asm.o")
    rc, out, err = run([AS_REF, "-mips4", "-G0", "-EB", "-I", ROOT, wrap, "-o", obj], cwd=ROOT)
    if rc:
        return "as (the function's .s): " + (err.strip().splitlines() or ["?"])[-1][:200]
    r = link(obj, func, vram, 0x90001230, work, "s")
    if isinstance(r, str):
        return "link (the function's .s): " + r
    text, addr, _ = r
    return sections_of(os.path.join(work, "fs.elf"), work), text[addr - vram:]


ASM_DIRS = ("nonmatchings", "matchings")  # splat writes a function already in C to matchings/


_RENAMED = None


def renamed_names():
    """The real names renames.txt (`old new` lines) gives functions; empty when there is no such file."""
    global _RENAMED
    if _RENAMED is None:
        _RENAMED = set()
        p = os.path.join(ROOT, "renames.txt")
        if os.path.exists(p):
            again = dict(rename_pairs())
            _RENAMED = {n for o, n in again.items() if o.startswith("func_")}
            _RENAMED |= {again[n] for n in _RENAMED if n in again}  # renamed a second time
    return _RENAMED


def rename_pairs():
    """renames.txt's (old, new) pairs; none when there is no such file."""
    p = os.path.join(ROOT, "renames.txt")
    if not os.path.exists(p):
        return []
    with open(p) as f:
        return [tuple(w) for w in (ln.split("#")[0].split() for ln in f) if len(w) == 2]


def is_func_file(path):
    """A function's .s (splat writes `glabel` for a function, `dlabel` for data), whatever its name:
    a renamed function's file is osCreatePiManager.s, not func_8000BE60_boot.s."""
    if path.endswith(".s") and (os.path.basename(path).startswith("func_")
                                or stem_of(path) in renamed_names()):
        return True  # a renamed one can be hand asm splat writes as data (dlabel): its name says it
    try:
        with open(path) as f:
            return "\nglabel " in f.read()
    except OSError:
        return False


def all_function_files():
    """Every function's .s, in C or not: (piece directory, path)."""
    for kind in ASM_DIRS:
        base = os.path.join(ROOT, "asm", kind)
        if not os.path.isdir(base):
            continue
        for d in sorted(os.listdir(base)):
            for n in sorted(os.listdir(os.path.join(base, d))):
                if n.endswith(".s") and is_func_file(os.path.join(base, d, n)):
                    yield d, os.path.join(base, d, n)


_SEGMENTS = (None, None)


def segments():
    """{file stem: the segment of re2.us.yaml it is in}, read again when the yaml changes."""
    global _SEGMENTS
    path = os.path.join(ROOT, "re2.us.yaml")
    stamp = os.path.getmtime(path)
    if _SEGMENTS[0] != stamp:
        found, cur = {}, None
        with open(path, encoding="utf-8") as f:
            for ln in f:
                m = re.match(r"\s*- name: (\S+)", ln)
                if m:
                    cur = m.group(1)
                m = re.match(r"\s*- \[0x[0-9A-Fa-f]+, [.\w]+, (\w+)", ln)
                if m:
                    found.setdefault(m.group(1), cur)
        _SEGMENTS = (stamp, found)
    return _SEGMENTS[1]


def segment_of(stem):
    return segments().get(stem, stem)


def sfile_of(func):
    seg = func.rsplit("_", 1)[-1] if re.search(r"_[a-z]+\d*$", func) else "boot"
    dirs = [n for n, s in segments().items() if s == seg] or ["boot"]
    for kind in ASM_DIRS:
        for d in dirs:
            p = os.path.join(ROOT, "asm", kind, d, func + ".s")
            if os.path.exists(p):
                return p
    for kind in ASM_DIRS:
        for dirpath, _, files in os.walk(os.path.join(ROOT, "asm", kind)):
            if func + ".s" in files:
                return os.path.join(dirpath, func + ".s")
    sys.exit(f"canon: no asm for {func}")


M2C_CONTEXTS = {}
M2C_CONTEXT_LOCK = threading.Lock()


def m2c_context(seg):
    """build/m2c_ctx/<seg>.i, src/<seg>.c preprocessed, made once a run: m2c's context."""
    with M2C_CONTEXT_LOCK:
        if seg not in M2C_CONTEXTS:
            d = os.path.join(ROOT, "build", "m2c_ctx")
            os.makedirs(d, exist_ok=True)
            ifile = os.path.join(d, seg + ".i")
            tc = toolchain_for(seg)
            run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-I", os.path.join(ROOT, "src"),
                 "-D_LANGUAGE_C", "-D__GNUC__=2", c_file(seg), ifile], cwd=ROOT)
            lf(ifile)
            with open(ifile, encoding="utf-8", errors="replace") as f:
                text = f.read()
            # m2c refuses a K&R definition in its context: the head and body go, the header's line stays
            text = re.sub(r"^[A-Za-z_][\w \*]*\b\w+\(\w+(?:, *\w+)*\)\n(?:.*\n)*?\}\n", "", text, flags=re.M)
            with open(ifile, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            M2C_CONTEXTS[seg] = ifile
    return M2C_CONTEXTS[seg]


def m2c_one(sfile):
    """(func, status, detail) for one function: m2c, then check."""
    info = function_info(sfile)
    if info is None:
        return None
    func = info[0]
    seg = os.path.basename(os.path.dirname(sfile))
    ctx = ["--context", os.environ["RE2_M2C_CONTEXT"]] if os.environ.get("RE2_M2C_CONTEXT") else []
    typed = os.environ.get("RE2_M2C_TYPED") and os.path.exists(c_file(seg))
    if typed:
        ctx = ["--context", m2c_context(seg)]
    rc, out, err = run([sys.executable, M2C, "-t", "mips-gcc-c", "--globals=used", "--valid-syntax",
                        "--no-cache", *ctx, sfile])
    outdir = os.path.join(ROOT, "build", os.environ.get("RE2_M2C_OUT", "m2c"), seg)
    os.makedirs(outdir, exist_ok=True)
    if rc or not out.strip():
        return func, "M2C", (err.strip().splitlines() or ["no output"])[-1][:200]
    csrc = PRELUDE + out
    if typed:  # the draft in its own file: the file's types, externs and prototypes are the draft's
        csrc = out
    with open(os.path.join(outdir, func + ".c"), "w", newline="\n") as f:
        f.write(csrc)
    if typed:
        with open(c_file(seg), encoding="utf-8") as f:
            whole = f.read()
        csrc = PRELUDE + re.sub(r'^INCLUDE_ASM\("[^"]+", ' + func + r'\);$', lambda m: out, whole, flags=re.M)
    work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
    try:
        status, detail, _ = check_source(func, csrc, sfile, work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return func, status, detail


def newer(target, *sources):
    if not os.path.exists(target):
        return True
    t = os.path.getmtime(target)
    return any(os.path.getmtime(s) > t for s in sources if os.path.exists(s))


def build_c(cfile):
    """build/src/<name>.o from src/<name>.c, or an error string."""
    name = os.path.splitext(os.path.basename(cfile))[0]
    out = os.path.join(ROOT, "build", "src", name + ".o")
    deps = [cfile, os.path.join(ROOT, "toolchains.txt"), os.path.join(ROOT, "re2.us.yaml")] + \
        [os.path.join(ROOT, "include", h) for h in os.listdir(os.path.join(ROOT, "include"))]
    for kind in ASM_DIRS:  # its INCLUDE_ASM .s files: a re-split after a rename rewrites them
        d = os.path.join(ROOT, "asm", kind, name)
        if os.path.isdir(d):
            deps += [os.path.join(d, n) for n in os.listdir(d)]
    if not newer(out, *deps):
        return None
    ifile, sfile = out[:-2] + ".i", out[:-2] + ".s"
    tc = toolchain_for(name)
    rc, o, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-I", os.path.join(ROOT, "src"),
                      "-D_LANGUAGE_C", "-D__GNUC__=2", cfile, ifile], cwd=ROOT)
    if rc:
        return f"{name}: cpp: {err.strip()[:300]}"
    lf(ifile)
    rc, o, err = cc1(ifile, sfile, cwd=ROOT, tc=tc)
    if rc:
        return f"{name}: cc1: {err.strip()[:6000]}"
    rc, o, err = run([tc["as"], *tc["asflags"], "-I", ROOT, sfile, "-o", out], cwd=ROOT)
    if rc:
        return f"{name}: as: {err.strip()[:600]}"
    # a split file's rodata ends where the next file's starts: when C emits its last constants
    # without the game's zero padding (hardware.c: 1.0f padded with 0xC zeros to 0x800BA680),
    # the shortfall is added at the end and the full build proves the bytes
    rc, o, err = run([os.path.join(BIN, "mips64-elf-size.exe"), "-A", out])
    sizes = {ln.split()[0]: int(ln.split()[1]) for ln in o.splitlines() if len(ln.split()) >= 2
             and ln.split()[1].isdigit()}
    pad = ""
    want = rodata_sizes().get(name)
    if want and 0 < want - sizes.get(".rodata", 0) < 16:
        pad += f"\n\t.section .rodata\n\t.space {want - sizes.get('.rodata', 0)}\n"
    # the nop padding after a file's last function (a zero gap in the game) is the file's too
    span = text_spans().get(name)
    if span:
        off, size = span
        gap = size - sizes.get(".text", 0)
        if gap > 0 and not any(baserom()[off + size - gap:off + size]):
            pad += f"\n\t.section .text\n\t.space {gap}\n"
    if pad:
        with open(sfile, "a", newline="\n") as f:
            f.write(pad + "\t.text\n")
        rc, o, err = run([tc["as"], *tc["asflags"], "-I", ROOT, sfile, "-o", out], cwd=ROOT)
        if rc:
            return f"{name}: as (padding): {err.strip()[:600]}"
    return None


_TEXT_SPANS, _BASEROM = None, None


def ovl001_base():
    """What to take from an ovl001 address for its offset in code.bin (re2.us.yaml's vram - start)."""
    with open(os.path.join(ROOT, "re2.us.yaml")) as f:
        m = re.search(r"- name: ovl001\n(?:    .*\n)*?    start: 0x(\w+)\n    vram: 0x(\w+)", f.read())
    return int(m.group(2), 16) - int(m.group(1), 16)


def yaml_rows(text):
    """[(offset in hex, type, name)] of every subsegment line of re2.us.yaml, in file order, both forms:
    `- [0x.., c, NAME]` (or `- [0x..]`, type and name "") and `- { start: 0x.., type: T, .., name: N }`."""
    rows = []
    for m in re.finditer(r"- \[0x([0-9A-Fa-f]+)(?:, ([.\w]+), ([\w/]+))?\]|- \{ *start: 0x([0-9A-Fa-f]+)([^}]*)\}", text):
        if m.group(1):
            rows.append((m.group(1), m.group(2) or "", m.group(3) or ""))
        else:
            kind, name = (re.search(k + r": *([\w./]+)", m.group(5)) for k in ("type", "name"))
            rows.append((m.group(4), kind.group(1), name.group(1)))
    return rows


def text_spans():
    """{C file name: (its text's offset in baserom/code.bin, its size)}, from re2.us.yaml."""
    global _TEXT_SPANS
    if _TEXT_SPANS is None:
        spans = {}  # filled first, published whole: build threads read it (a half-filled dict lost pads)
        with open(os.path.join(ROOT, "re2.us.yaml")) as f:
            rows = yaml_rows(f.read())
        for (off, kind, nm), nxt in zip(rows, rows[1:]):
            if kind in ("c", "cpp", "hasm"):
                spans[nm] = (int(off, 16), int(nxt[0], 16) - int(off, 16))
        _TEXT_SPANS = spans
    return _TEXT_SPANS


def baserom():
    global _BASEROM
    if _BASEROM is None:
        with open(os.path.join(ROOT, "baserom", "code.bin"), "rb") as f:
            _BASEROM = f.read()
    return _BASEROM


_RODATA_SIZES = None


def rodata_sizes():
    """{split file name: its rodata's size in the game}, from re2.us.yaml's subsegments."""
    global _RODATA_SIZES
    if _RODATA_SIZES is None:
        sizes = {}  # published whole, as text_spans
        with open(os.path.join(ROOT, "re2.us.yaml")) as f:
            rows = yaml_rows(f.read())
        for (off, kind, nm), nxt in zip(rows, rows[1:]):
            if kind == ".rodata" and segment_of(nm) in SPLIT_PIECES:
                sizes[nm] = int(nxt[0], 16) - int(off, 16)
        _RODATA_SIZES = sizes
    return _RODATA_SIZES


GAS_MODERN = os.path.join(BIN, "mips64-elf-as.exe")


def build_asm(sfile, out):
    """Data and binary assets: splat's modern macro.inc needs a modern gas (no code here)."""
    if not newer(out, sfile):
        return None
    rc, o, err = run([GAS_MODERN, "-march=vr4300", "-mabi=32", "-G0", "-EB", "-no-pad-sections", "-I", ROOT,
                      "-I", os.path.join(ROOT, "include"), sfile, "-o", out], cwd=ROOT)
    return f"{os.path.basename(sfile)}: as: {err.strip()[:600]}" if rc else None


def build_src_s(sfile, out, tc=None):
    """A hand-written source .s in src/. With #include it is a library's own file (ultralib's):
    cpp as ultralib's gcc.mk runs it (assembler-with-cpp), then the file's toolchain's gas.
    Without, it is plain gas source (the GSM decoder): build_asm. A given tc (scheck) always
    builds, with that toolchain."""
    yaml = os.path.join(ROOT, "re2.us.yaml")  # an object a split from another yaml left (boot.o
    if newer(out, yaml) and os.path.exists(out):  # built from a stray boot.c) is rebuilt
        os.remove(out)
    with open(sfile) as f:
        if "#include" not in f.read():
            return build_asm(sfile, out)
    deps = [sfile, os.path.join(ROOT, "toolchains.txt")]
    if tc is None and not newer(out, *deps):
        return None
    name = os.path.splitext(os.path.basename(sfile))[0]
    tc = tc or toolchain_for(name)
    ifile = out[:-2] + ".i.s"
    rc, o, err = run([tc["cppexe"], *tc["cpp"], "-lang-asm", "-P", "-DMIPSEB", "-D_LANGUAGE_ASSEMBLY",
                      "-D_MIPS_SIM=1", "-D_ULTRA64", "-D_MIPS_SZLONG=32", "-I", os.path.join(ROOT, "include"),
                      # a copied file's quoted includes (threadasm.h) are in its ultralib folder
                      "-I", os.path.join(ROOT, "lib", "ultralib", "src", "os"),
                      sfile, ifile], cwd=ROOT)
    if rc:
        return f"{name}: cpp: {err.strip()[:300]}"
    lf(ifile)
    rc, o, err = run([tc["as"], *tc["asflags"], ifile, "-o", out], cwd=ROOT)
    return f"{name}: as: {err.strip()[:600]}" if rc else None


def scheck(sfile, piece_file, tcname=None):
    """A source .s (a library's own, or hand-written) against the game: its .text built with the
    file's toolchain (or TCNAME) and compared with the text span re2.us.yaml gives PIECE_FILE."""
    spans = text_spans()
    if piece_file not in spans:
        print(f"canon scheck: {piece_file} has no c span in re2.us.yaml")
        return 1
    off, size = spans[piece_file]
    tc = TOOLCHAINS[tcname] if tcname else toolchain_for(piece_file)
    d = os.path.join(ROOT, "build", "scheck")
    os.makedirs(d, exist_ok=True)
    obj = os.path.join(d, piece_file + ".o")
    err = build_src_s(os.path.abspath(sfile), obj, tc)
    if err:
        print(f"canon scheck: {err}")
        return 1
    binf = obj[:-2] + ".text.bin"
    run([os.path.join(BIN, "mips64-elf-objcopy.exe"), "-O", "binary", "-j", ".text", obj, binf])
    with open(binf, "rb") as f:
        got = f.read()
    want = baserom()[off:off + size]
    # an unlinked object's relocated words (la, jal, %hi/%lo) hold no address yet: not compared
    rc, o, err = run([os.path.join(BIN, "mips64-elf-objdump.exe"), "-r", "-j", ".text", obj])
    relocs = {int(ln.split()[0], 16) & ~3 for ln in o.splitlines() if re.match(r"[0-9a-f]{8} ", ln)}
    n = min(len(got), len(want))
    bad = [i for i in range(0, n - 3, 4) if i not in relocs and got[i:i + 4] != want[i:i + 4]]
    if not bad and len(got) == size:
        print(f"canon scheck: {piece_file}: MATCH ({size:#x} bytes, {len(relocs)} relocated words "
              f"not compared, {tcname or 'its toolchain'})")
        return 0
    first = bad[0] if bad else n
    print(f"canon scheck: {piece_file}: DIFF: {len(got):#x} bytes built, {size:#x} in the game; "
          f"first difference at +{first:#x}; {len(bad)} of {n // 4} words differ")
    return 1


def link_second_slot(auto):
    """build/code_slot2.bin: the link again, with the enemy overlays where a room's second kind of enemy is loaded. The
    cartridge holds only the bytes that change (re2_rom.py's second_slot_patch). AUTO: the build's -T arguments."""
    with open(os.path.join(ROOT, "re2.ld")) as f:
        script = re.sub(rf"(?m)^(    \.ovl\d+) 0x{ENEMY_SLOTS[0]:08X} :", rf"\1 0x{ENEMY_SLOTS[1]:08X} :", f.read())
    with open(os.path.join(ROOT, "build", "re2_slot2.ld"), "w", newline="\n") as f:
        f.write(script)
    out = os.path.join(ROOT, "build", "code_slot2.bin")
    if os.path.exists(out):
        os.remove(out)
    rc, o, err = run([LD, "-m", "elf32ebmip", "--no-warn-mismatch", "-T", "build/re2_slot2.ld", *auto,
                      "-T", "undefined_syms.txt", "-o", "build/re2_slot2.elf"], cwd=ROOT)
    if not rc:
        rc, o, err = run([OBJCOPY, "-O", "binary", os.path.join(ROOT, "build", "re2_slot2.elf"), out])
    if rc or not os.path.exists(out):
        print("link, second slot: " + err.strip()[:2000])
        return 1
    return 0


def build(jobs):
    for d in ("src", "src/rsp", "asm/data", "assets"):
        os.makedirs(os.path.join(ROOT, "build", d), exist_ok=True)
    tasks = []
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(C_EXT):
            tasks.append((build_c, (os.path.join(ROOT, "src", n),)))
        elif n.endswith(".s"):  # hand-written source (hasm_in_src_path)
            tasks.append((build_src_s, (os.path.join(ROOT, "src", n),
                                        os.path.join(ROOT, "build", "src", stem_of(n) + ".o"))))
    rsp = os.path.join(ROOT, "src", "rsp")  # the RSP microcode: src/rsp/NAME.s over splat's assets/rsp/*.bin
    for n in sorted(os.listdir(rsp)) if os.path.isdir(rsp) else []:
        if n.endswith(".s"):
            tasks.append((build_asm, (os.path.join(rsp, n),
                                      os.path.join(ROOT, "build", "src", "rsp", stem_of(n) + ".o"))))
    for n in sorted(os.listdir(os.path.join(ROOT, "asm"))):  # hand-written asm pieces
        if n.endswith(".s"):
            tasks.append((build_asm, (os.path.join(ROOT, "asm", n),
                                      os.path.join(ROOT, "build", "asm", stem_of(n) + ".o"))))
    for n in sorted(os.listdir(os.path.join(ROOT, "asm", "data"))):
        if n.endswith(".s"):
            tasks.append((build_asm, (os.path.join(ROOT, "asm", "data", n),
                                      os.path.join(ROOT, "build", "asm", "data", stem_of(n) + ".o"))))
    for n in sorted(os.listdir(os.path.join(ROOT, "assets"))):
        if n.endswith(".bin"):
            s = os.path.join(ROOT, "build", "assets", n[:-4] + ".s")
            with open(s, "w", newline="\n") as f:
                f.write(f'.section .data\n.incbin "assets/{n}"\n')
            tasks.append((build_asm, (s, s[:-2] + ".o")))
    with ThreadPoolExecutor(jobs) as pool:
        errors = [e for e in pool.map(lambda t: t[0](*t[1]), tasks) if e]
    if errors:
        print("\n".join(errors))
        return 1
    elf = os.path.join(ROOT, "build", "re2.elf")
    auto = []  # splat's addresses, each only for a name no object defines
    for n in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt", "renamed_syms.ld"):
        with open(os.path.join(ROOT, n)) as f, open(os.path.join(ROOT, "build", n), "w", newline="\n") as g:
            g.write(re.sub(r"^(\w+ = 0x[0-9A-Fa-f]+);", r"PROVIDE(\1);", f.read(), flags=re.M))
        auto += ["-T", "build/" + n]
    rc, o, err = run([LD, "-m", "elf32ebmip", "--no-warn-mismatch", "-T", "re2.ld", *auto,
                      "-T", "undefined_syms.txt",
                      "-Map", "build/re2.map", "-o", elf], cwd=ROOT)
    if rc:
        print("link: " + err.strip()[:2000])
        return 1
    rc, o, err = run([NM, elf])
    moved = [(nm, int(a, 16) & 0xFFFFFFFF) for a, nm in re.findall(r"^([0-9a-f]+) [bB] (\w+)$", o, re.M)
             if named_symbols().get(nm, int(a, 16) & 0xFFFFFFFF) != int(a, 16) & 0xFFFFFFFF]
    for nm, a in moved[:20]:
        print(f"canon build: .bss {nm} is at 0x{a:08X}, the game's at 0x{named_symbols()[nm]:08X}")
    if len(moved) > 20:
        print(f"canon build: .bss and {len(moved) - 20} more")
    out = os.path.join(ROOT, "build", "code.bin")
    if os.path.exists(out):  # never the last build's bytes
        os.remove(out)
    rc, o, err = run([OBJCOPY, "-O", "binary", elf, out])
    if rc or not os.path.exists(out):
        print("objcopy: " + err.strip()[:2000])
        return 1
    if link_second_slot(auto):
        return 1
    with open(out, "rb") as f:
        got = f.read()
    with open(os.path.join(ROOT, "baserom", "code.bin"), "rb") as f:
        want = f.read()
    if got == want:
        print(f"canon build: build/code.bin MATCHES baserom/code.bin ({len(got):,} bytes)")
        return 0
    first = next((i for i in range(min(len(got), len(want))) if got[i] != want[i]), min(len(got), len(want)))
    print(f"canon build: build/code.bin DIFFERS: {len(got):,} bytes against {len(want):,}; "
          f"first difference at file offset 0x{first:X}")
    if len(got) == len(want):  # same length: every function that differs, not only the first
        spans = []
        for d, p in all_function_files():
            info = function_info(p)
            if info:
                spans.append((info[2], info[1], info[0]))
        covered = 0
        for off, size, name in sorted(spans):
            words = sum(1 for i in range(off, off + size, 4) if got[i:i + 4] != want[i:i + 4])
            if words:
                covered += words
                print(f"canon build:   {name}: {words} of {size // 4} words")
        rest = sum(1 for i in range(0, len(got), 4) if got[i:i + 4] != want[i:i + 4]) - covered
        print(f"canon build:   {rest} words differ outside functions (data, rodata)")
    # piece by piece: the yaml's starts are the game's offsets, the map's ROM_START/END the build's
    with open(os.path.join(ROOT, "re2.us.yaml")) as f:
        y = f.read()
    names = re.findall(r"- name: (\S+)\n\s+type: code\n\s+start: 0x([0-9A-F]+)", y)
    want_at = [(n, int(s, 16)) for n, s in names] + [("end", len(want))]
    with open(os.path.join(ROOT, "build", "re2.map")) as f:
        mp = f.read()
    for (n, s), (_, e) in zip(want_at, want_at[1:]):
        a = re.search(r"0x([0-9a-f]+)\s+" + n + r"_ROM_START = ", mp)
        b = re.search(r"0x([0-9a-f]+)\s+" + n + r"_ROM_END = ", mp)
        if not (a and b):
            continue
        a, b = int(a.group(1), 16), int(b.group(1), 16)
        g, w = got[a:b], want[s:e]
        if g != w:
            d = next((i for i in range(min(len(g), len(w))) if g[i] != w[i]), min(len(g), len(w)))
            print(f"  {n:<8} built 0x{len(g):X} bytes, game 0x{len(w):X}; first difference at +0x{d:X}")
    return 1


SPLIT_PIECES = ("ovl001", "boot", "ovl002")  # pieces split into their source files (re2_rom.py FILE_SPLIT)
NO_BALIGN_PIECES = ("ovl001",)  # fixasm: no .balign 16 here (boot's KMC objects keep it)
BRANCH = re.compile(r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s+)(b(?!reak)\w*)\s+(?:[^,]+,\s*)*(\.?\w+)\s*$")


def fixasm():
    """Rewrite out-of-function branches as .word; returns (files changed, lines changed)."""
    base = os.path.join(ROOT, "asm", "nonmatchings")
    files = lines = 0
    for d in os.listdir(base):
        for n in os.listdir(os.path.join(base, d)):
            p = os.path.join(base, d, n)
            with open(p) as f:
                text = f.read().split("\n")
            labels = {m.group(1) for m in (re.match(r"^\s*(\.?\w+):", t) for t in text) if m}
            labels |= {t.split()[1] for t in text
                       if t.split()[:1] in (["glabel"], ["jlabel"], ["alabel"], ["dlabel"])}
            changed = False
            # not in a piece split into its source files: there each file's rodata is its own
            # object, which may start 8- but not 16-aligned, and gas aligns relative to the
            # section's start (ovl001 0x800B97D0 moved 8 bytes)
            split = segment_of(d) in NO_BALIGN_PIECES
            if not split and not n.startswith("func_") and text[:1] == [".section .rodata"] and \
                    ".balign 16" not in text[:3]:
                # the block's address from its first word (a renamed block is __libm_qnan_f.s)
                m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", "\n".join(text[:20]))
                if m and int(m.group(1), 16) % 16 == 0:
                    text.insert(1, ".balign 16")
                    changed = True
            ends = {t.split()[1] for t in text if t.startswith("endlabel ")}
            for i, t in enumerate(text):
                if t.startswith("jlabel ") and t.split()[1] in ends:
                    text[i] = "glabel " + t.split()[1]  # a function a pointer table names
                    changed = True
                    continue
                m = BRANCH.match(t)
                if m and m.group(4) not in labels:
                    text[i] = (f"{m.group(1)}.word 0x{m.group(2)} /* {m.group(3)} to {m.group(4)}, outside this "
                               "function: data, or a function splat ended early */")
                    changed = True
                    lines += 1
            if changed:
                files += 1
                with open(p, "w", newline="\n") as f:
                    f.write("\n".join(text))
    return files, lines


GENERATED = ["asm", "baserom", "assets", "re2.ld", "undefined_funcs_auto.txt", "undefined_syms_auto.txt",
             "renamed_syms.ld", "symbol_addrs_ida.txt"]


def worktree(name):
    wt = os.path.join(os.path.dirname(ROOT), "wt", "re2-" + name)
    if os.path.exists(wt):
        sys.exit(f"canon: {wt} exists")
    rc, out, err = run(["git", "worktree", "add", "-q", "-b", f"wt/{name}", wt, "HEAD"], cwd=ROOT)
    if rc:
        sys.exit("canon: git worktree add: " + err.strip())
    for g in GENERATED:
        src = os.path.join(ROOT, g)
        if os.path.isdir(src):
            shutil.copytree(src, os.path.join(wt, g))
        elif os.path.exists(src):
            shutil.copy2(src, os.path.join(wt, g))
    os.makedirs(os.path.join(wt, "build"), exist_ok=True)  # git-ignored; trace's mkdtemp needs it
    worktree_sub(name)
    print(f"canon: worktree {wt} (branch wt/{name})")


def worktree_sub(name):
    """lib/ultralib in a worktree, from the main repo's clone (no network), LF endings: CRLF breaks
    ultralib's `\\` macro continuations."""
    wt = os.path.join(os.path.dirname(ROOT), "wt", "re2-" + name)
    subs = [s for s in ("ultralib", "zlib") if os.path.isdir(os.path.join(ROOT, "lib", s, ".git"))
            or os.path.isfile(os.path.join(ROOT, "lib", s, ".git"))]
    urls = [a for s in subs for a in ("-c", f"submodule.lib/{s}.url={os.path.join(ROOT, 'lib', s)}")]
    run(["git", "-c", "protocol.file.allow=always", *urls, "submodule", "update", "--init", "-q"], cwd=wt)
    for s in subs:
        sub = os.path.join(wt, "lib", s)
        for cmd in (["config", "core.autocrlf", "false"], ["rm", "-rq", "--cached", "."], ["reset", "-q", "--hard"]):
            rc, out, err = run(["git", *cmd], cwd=sub)
            if rc:
                sys.exit(f"canon: lib/{s} in {wt}: git {' '.join(cmd)}: {err.strip()}")


def worktree_remove(name):
    wt = os.path.join(os.path.dirname(ROOT), "wt", "re2-" + name)
    # its drafts are kept: removing the worktree deletes them
    scratch = os.path.join(wt, "build", "scratch")
    if os.path.isdir(scratch):
        n = 1
        while True:
            keep = os.path.join(os.path.dirname(ROOT), "wt", "archive", f"{name}-{n}")
            if not os.path.exists(keep):
                break
            n += 1
        shutil.copytree(scratch, keep)
        print(f"canon: drafts kept in {keep}")
    rc, out, err = run(["git", "worktree", "remove", "--force", wt], cwd=ROOT)
    print(f"canon: removed {wt}" if rc == 0 else "canon: git worktree remove: " + err.strip())


INS = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)$")


def shape(sfile):
    """The function's words with every address field masked: a word whose operands carry a
    %hi/%lo or a symbol (func_/D_/jtbl_) loses its low 16 bits (26 for j/jal). Branch offsets and
    plain immediates stay. None for a file with no function."""
    words = []
    inside = False
    with open(sfile) as f:
        for line in f:
            if line.startswith("glabel "):
                inside = True
                continue
            if line.startswith("endlabel "):
                break
            m = INS.match(line) if inside else None
            if not m:
                continue
            w, mn, ops = int(m.group(1), 16), m.group(2), m.group(3)
            if mn in ("jal", "j") and not ops.startswith("$"):
                w &= 0xFC000000
            elif "%hi(" in ops or "%lo(" in ops or re.search(r"\b(?:func|D|jtbl)_[0-9A-F]{8}", ops):
                w &= 0xFFFF0000
            words.append(w)
    return tuple(words) if words else None


def twins():
    groups = {}
    for d, p in all_function_files():
        s = shape(p)
        if s and len(s) > 2:
            groups.setdefault(s, []).append(stem_of(p))
    return [g for g in groups.values() if len(g) > 1]


SYM = re.compile(r"\b(?:func|D|jtbl)_[0-9A-F]{8}(?:_\w+?)?(?=\b|\))")


def operand_symbols(sfile):
    """[(instruction index, [names in its operands])] of a function's .s."""
    out, inside, i = [], False, 0
    with open(sfile) as f:
        for line in f:
            if line.startswith("glabel "):
                inside = True
                continue
            if line.startswith("endlabel "):
                break
            m = INS.match(line) if inside else None
            if m:
                out.append((i, SYM.findall(m.group(3))))
                i += 1
    return out


def twinapply(func, cfile, outdir, only=None, group=None):
    with open(cfile) as f:
        csrc = f.read()
    if "common.h" not in csrc:
        csrc = PRELUDE + csrc
    group = group or next((g for g in twins() if func in g), [])
    os.makedirs(outdir, exist_ok=True)
    a = operand_symbols(sfile_of(func))
    results = []
    for twin in group:
        if twin == func or (only is not None and twin not in only):
            continue
        b = operand_symbols(sfile_of(twin))
        mapping, bad = {func: twin}, False
        for (_, sa), (_, sb) in zip(a, b):
            for x, y in zip(sa, sb):
                if mapping.setdefault(x, y) != y:
                    bad = True
        # two donor globals onto one twin global (ovl001's six tables are one word in ovl020/028/033/034):
        # one C name cannot stand for both, so it is refused, not a cc1 "conflicting types" ERROR
        bad = bad or len({y for x, y in mapping.items() if x != y}) < len([x for x, y in mapping.items() if x != y])
        if bad or len(a) != len(b):
            results.append((twin, "REFUSED", "names do not pair one to one"))
            continue
        out = re.sub(r"\b(?:func|D|jtbl)_[0-9A-F]{8}(?:_[A-Za-z0-9]+)?\b",
                     lambda m: mapping.get(m.group(0), m.group(0)), csrc)
        # the twin's globals take the donor's types (the donor's are declared in its header)
        decls = "".join(f"extern __typeof__({x}) {y};\n" for x, y in mapping.items()
                        if x != y and x.startswith("D_") and y in out)
        if decls:
            cut = out.rfind("#include")
            cut = out.index("\n", cut) + 1 if cut >= 0 else 0
            out = out[:cut] + decls + out[cut:]
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, _ = check_source(twin, out, sfile_of(twin), work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        if status == "MATCH":
            with open(os.path.join(outdir, twin + ".c"), "w", newline="\n") as f:
                f.write(out)
        results.append((twin, status, detail))
    return results


def ends_a_file(sfile):
    """True if the function's .s has nop padding after its endlabel: the game's file ends there, and
    in one C file per piece the padding would be lost (until the pieces are split into files)."""
    with open(sfile) as f:
        tail = f.read().split("endlabel ", 1)
    return len(tail) == 2 and re.search(r"\*/\s+nop\b", tail[1]) is not None


def apply(drafts, piece):
    """(applied, put back) for one piece: DIR/<func>.c drafts into src/<piece>.c."""
    path = c_file(piece)
    with open(path) as f:
        orig = f.read()
    have = {}
    for n in os.listdir(drafts):
        # only the drafts of functions this file has an INCLUDE_ASM line for
        if n.endswith(C_EXT) and f", {stem_of(n)});" in orig:
            with open(os.path.join(drafts, n)) as f:
                have[stem_of(n)] = f.read().replace(PRELUDE, "").strip() + "\n"
    def mid_file_padding(fn):  # padding with more of the file after it: C cannot give it there
        rest = orig.split(f'INCLUDE_ASM("asm/nonmatchings/{piece}", {fn});', 1)[1]
        return ends_a_file(sfile_of(fn)) and re.search(r"INCLUDE_ASM\(|^\w[^;{]*\)\s*\{", rest, re.M)
    use = {fn for fn in have if f'INCLUDE_ASM("asm/nonmatchings/{piece}", {fn});' in orig
           and not mid_file_padding(fn)}
    back, retried = set(), set()
    # m2c's macros (M2C_UNK, M2C_FIELD): counted as FAKEs by `done` until replaced by real types
    if any("M2C_" in have[fn] for fn in use) and '"m2c_macros.h"' not in orig:
        orig = orig.replace('#include "common.h"\n', '#include "common.h"\n#include "m2c_macros.h"\n', 1)
    while True:
        text, spans = orig, {}
        for fn in sorted(use - back):
            text = text.replace(f'INCLUDE_ASM("asm/nonmatchings/{piece}", {fn});',
                                f"/* {fn} begin */\n{have[fn]}/* {fn} end */")
        lines = text.split("\n")
        cur = None
        for i, ln in enumerate(lines, 1):
            m = re.match(r"/\* (\S+) (begin|end) \*/", ln)
            if m and m.group(2) == "begin":
                cur = m.group(1)
            elif m:
                cur = None
            elif cur:
                spans[i] = cur
        text = "\n".join(ln for ln in lines if not re.match(r"/\* \S+ (begin|end) \*/", ln))
        # line numbers shift by the removed markers: map again on the stripped text
        kept, owner = [], {}
        for i, ln in enumerate(lines, 1):
            if re.match(r"/\* \S+ (begin|end) \*/", ln):
                continue
            kept.append(ln)
            if i in spans:
                owner[len(kept)] = spans[i]
        with open(path, "w", newline="\n") as f:
            f.write(text)
        err = build_c(path)
        if not err:
            return len(use - back), len(back)
        if os.environ.get("RE2_DEBUG"):
            print(err[:1500])
        hit = {owner[int(m.group(1))] for m in re.finditer(r"\.c(?:pp)?:(\d+):", err) if int(m.group(1)) in owner}
        if not hit:  # an error outside any inserted function: give up on this piece
            with open(path, "w", newline="\n") as f:
                f.write(orig)
            print(f"  {piece}: {err[:300]}")
            return 0, len(use)
        # second try for a clashing draft: drop its own declarations of names the file already
        # declares (the file's type wins; the build, not this, proves the bytes)
        for fn in hit:
            if fn in retried:
                back.add(fn)
                continue
            retried.add(fn)
            others = text.replace(have[fn], "")
            kept = []
            for ln in have[fn].split("\n"):
                m = re.match(r"^(?:extern\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*(\([^;{]*\)|\[[^\]]*\])?\s*;\s*(/\*.*\*/)?$", ln)
                if m and re.search(r"\b" + re.escape(m.group(1)) + r"\b", others):
                    continue
                kept.append(ln)
            have[fn] = "\n".join(kept)


def lnk_sections(path):
    """{section name: bytes} from a Psy-Q LNK (version 2) object, code and zero fill only; the
    patch (relocation) records are skipped, so relocated fields keep asn64's placeholder."""
    import struct as st
    with open(path, "rb") as f:
        d = f.read()
    if d[:4] != b"LNK\x02":
        raise ValueError("not a LNK v2 object")
    i, names, data, cur = 4, {}, {}, None

    def pstr(i):
        n = d[i]
        return d[i + 1:i + 1 + n].decode("latin-1"), i + 1 + n

    def expr(i):  # a relocation expression: skip it
        op = d[i]
        i += 1
        if op == 0x00:
            return i + 4
        if op in (0x02, 0x04, 0x06, 0x0C, 0x16):
            return i + 2
        return expr(expr(i))  # a binary operator
    while i < len(d):
        t = d[i]
        i += 1
        if t == 0:
            break
        elif t == 2:
            n = st.unpack_from("<H", d, i)[0]
            data.setdefault(cur, bytearray()).extend(d[i + 2:i + 2 + n])
            i += 2 + n
        elif t == 6:
            cur = st.unpack_from("<H", d, i)[0]
            i += 2
        elif t == 8:
            n = st.unpack_from("<I", d, i)[0]
            data.setdefault(cur, bytearray()).extend(b"\0" * n)
            i += 4
        elif t == 10:
            i = expr(i + 3)
        elif t == 12:
            _, i = pstr(i + 8)
        elif t == 14:
            _, i = pstr(i + 2)
        elif t == 16:
            idx = st.unpack_from("<H", d, i)[0]
            names[idx], i = pstr(i + 5)
        elif t == 18:
            _, i = pstr(i + 6)
        elif t == 28:
            _, i = pstr(i + 2)
        elif t == 46:
            i += 1
        elif t == 48:
            _, i = pstr(i + 8)
        elif t == 74:
            _, i = pstr(i + 2 + 4 + 2 + 4 + 2 + 4 + 2 + 4 + 4)
        elif t == 76:
            i += 2 + 4 + 4
        elif t in (78, 80):
            i += 2 + 4 + 4
        elif t == 82:
            i += 2 + 4 + 2 + 2 + 4
            _, i = pstr(i)
        elif t == 84:
            i += 2 + 4 + 2 + 2 + 4
            _, i = pstr(i)
            n = st.unpack_from("<H", d, i)[0]
            i += 2 + 4 * n
            _, i = pstr(i)
        else:
            raise ValueError(f"LNK record {t} at 0x{i - 1:X} not known")
    return {names.get(k, str(k)): bytes(v) for k, v in data.items()}


def snverify(cfile, work):
    """(asn64 words, reproduction words, differing indexes) for the .text of one C file."""
    tc = toolchain_for(stem_of(cfile))
    if not tc["snfix"]:
        raise RuntimeError("not built with SN64")
    base = os.path.join(work, stem_of(cfile))
    rc, o, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-I", os.path.join(ROOT, "src"), "-D_LANGUAGE_C",
                      "-D__GNUC__=2", "-DPERMUTER", os.path.join(ROOT, cfile), base + ".i"])
    if rc:
        raise RuntimeError("cpp: " + err)
    lf(base + ".i")
    rc, o, err = cc1(base + ".i", base + ".fix.s", tc=tc)  # the build's own step; it leaves the .i as the compiler reads it
    if rc:
        raise RuntimeError("cc1: " + err)
    rc, o, err = run([tc["cc1"], *tc["cflags"], base + ".i", "-o", base + ".raw.s"])
    if rc:
        raise RuntimeError("cc1: " + err)
    with open(base + ".raw.s", encoding="latin-1") as f:
        raw = f.read()
    # SN's own assembler: DOS lines, the ELF-only directives commented out (as Turok 2's build)
    dos = re.sub(r"^(\s*)\.(type|size|version)\b", r"\1#.\2", raw, flags=re.M)
    with open(base + ".dos.s", "w", encoding="latin-1", newline="\r\n") as f:
        f.write(dos)
    rc, o, err = run([os.path.join(VENDOR, "sn64", "asn64.exe"), "-o", base + ".obj", base + ".dos.s"])
    if not os.path.exists(base + ".obj"):
        raise RuntimeError("asn64: " + (o + err)[-400:])
    sn = lnk_sections(base + ".obj").get(".text", b"")
    with open(base + ".sn.bin", "wb") as f:  # asn64's code, for objdump -b binary (RE2_KEEP=1)
        f.write(sn)
    # the reproduction
    rc, o, err = run([tc["as"], *tc["asflags"], "-I", ROOT, base + ".fix.s", "-o", base + ".o"], cwd=ROOT)
    if rc:
        raise RuntimeError("gas: " + err)
    run([OBJCOPY, "-O", "binary", "-j", ".text", base + ".o", base + ".bin"])
    with open(base + ".bin", "rb") as f:
        ours = f.read()
    a = [int.from_bytes(sn[o:o + 4], "big") for o in range(0, len(sn) - 3, 4)]
    b = [int.from_bytes(ours[o:o + 4], "big") for o in range(0, len(ours) - 3, 4)]
    while a and a[-1] == 0 and len(a) > len(b):  # alignment padding, whole words only (a store
        a.pop()                                  # with a relocated 0 offset ends in zero bytes)
    while b and b[-1] == 0 and len(b) > len(a):
        b.pop()
    diff = []
    for k in range(max(len(a), len(b))):
        x, y = (a[k] if k < len(a) else None), (b[k] if k < len(b) else None)
        if x == y:
            continue
        # a relocated field: the same instruction with a different address half
        if x is not None and y is not None and x >> 26 == y >> 26 and (
                (x >> 26 in (2, 3)) or (x & 0xFFFF0000) == (y & 0xFFFF0000)):
            continue
        diff.append(k)
    # the constants too: asn64's .rdata (literals and jump tables) against ours, word by word; a
    # jump-table word holds 0 in asn64's object (the address is a patch) and its offset in ours
    sn_ro = lnk_sections(base + ".obj").get(".rdata", b"")
    with open(base + ".sn.ro.bin", "wb") as f:
        f.write(sn_ro)
    our_ro = b""
    for sect in (".rdata", ".rodata"):
        p = f"{base}.ro{sect}.bin"
        run([OBJCOPY, "-O", "binary", "-j", sect, base + ".o", p])
        if os.path.exists(p):
            with open(p, "rb") as f:
                our_ro += f.read()
    sw = [int.from_bytes(sn_ro[o:o + 4], "big") for o in range(0, len(sn_ro) - 3, 4)]
    ow = [int.from_bytes(our_ro[o:o + 4], "big") for o in range(0, len(our_ro) - 3, 4)]
    while sw and sw[-1] == 0 and len(sw) > len(ow):
        sw.pop()
    while ow and ow[-1] == 0 and len(ow) > len(sw):
        ow.pop()
    if len(sw) != len(ow) or any(x != y and x != 0 for x, y in zip(sw, ow)):
        diff.append("rodata")
    return a, b, diff


def compile_c(cfile, out):
    """cpp -> cc1 -> gas for one C file (no link); an error string or None."""
    base = os.path.splitext(out)[0]
    rc, o, err = run([CPP, "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C", "-D__GNUC__=2",
                      cfile, base + ".i"])
    if rc:
        return "cpp: " + err
    tc = TOOLCHAINS.get(os.environ.get("RE2_TOOLCHAIN_ALL", ""), TOOLCHAINS["sn64"])  # compile.sh's
    rc, o, err = cc1(base + ".i", base + ".s", tc=tc)
    if rc:
        return "cc1: " + err
    rc, o, err = run([tc["as"], *tc["asflags"], "-I", ROOT, base + ".s", "-o", out], cwd=ROOT)
    return "as: " + err if rc else None


def permuter_dir(func, cfile):
    d = os.path.join(ROOT, "permuter", func)
    os.makedirs(d, exist_ok=True)
    with open(cfile) as f:
        csrc = f.read()
    raw = os.path.join(d, "raw.c")
    with open(raw, "w", newline="\n") as f:
        f.write(with_prelude(csrc))
    # the permuter runs its own cpp on base.c: give it the preprocessed source (no #include), with
    # the file's toolchain's cpp flags (zlib's headers) and a parked function's C (NON_MATCHING)
    tc = toolchain_for(os.path.basename(os.path.dirname(sfile_of(func))))
    rc, o, err = run([CPP, "-P", *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
                      "-D__GNUC__=2", "-DPERMUTER", "-DNON_MATCHING", raw, os.path.join(d, "base.c")])
    if rc:
        sys.exit("canon: cpp: " + err)
    rel = os.path.relpath(sfile_of(func), ROOT).replace("\\", "/")
    wrap = os.path.join(d, "target.s")
    with open(wrap, "w", newline="\n") as f:
        f.write('.include "include/labels.inc"\n.set noat\n.set noreorder\n.set mips4\n.section .text\n'
                f'.include "{rel}"\n')
    rc, o, err = run([AS_REF, "-mips4", "-G0", "-EB", "-I", ROOT, wrap, "-o", os.path.join(d, "target.o")], cwd=ROOT)
    if rc:
        sys.exit("canon: target: " + err)
    py = sys.executable.replace("\\", "/")
    me = os.path.abspath(__file__).replace("\\", "/")
    tcname = next((k for k, v in TOOLCHAINS.items() if v is tc), "sn64")  # snpp for ovl002's C++
    with open(os.path.join(d, "compile.sh"), "w", newline="\n") as f:
        f.write(f'#!/bin/bash\nRE2_TOOLCHAIN_ALL={tcname} "{py}" "{me}" compile "$@"\n')
    with open(os.path.join(d, "settings.toml"), "w", newline="\n") as f:
        f.write(f'func_name = "{func}"\ncompiler_type = "gcc"\n')
    print(f"canon: {d}")


def hdrclash():
    """Extern data names declared in more than one header (one-line `extern TYPE NAME[...];`):
    CLASH where the types differ, since two such headers cannot be included by one file."""
    decl = re.compile(r"^\s*extern\s+([^;()]*?)\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*;")
    seen = {}  # name: [(header, normalized type)]
    inc = os.path.join(ROOT, "include")
    for h in sorted(os.listdir(inc)):
        if not h.endswith(".h"):
            continue
        with open(os.path.join(inc, h), encoding="utf-8", errors="replace") as f:
            for ln in f:
                m = decl.match(ln.split("/*")[0].split("//")[0])
                if m:
                    ty = " ".join((m.group(1) + " " + re.sub(r"\[[^\]]*\]", "[]", m.group(3))).split())
                    seen.setdefault(m.group(2), []).append((h, ty))
    multi = {n: v for n, v in seen.items() if len({h for h, _ in v}) > 1}
    clash = {n: v for n, v in multi.items() if len({t for _, t in v}) > 1}
    for n in sorted(clash):
        print(f"CLASH {n}: " + "; ".join(f"{h} {t}" for h, t in clash[n]))
    pairs = {}
    for v in clash.values():
        hs = sorted({h for h, _ in v})
        for i in range(len(hs)):
            for j in range(i + 1, len(hs)):
                pairs[(hs[i], hs[j])] = pairs.get((hs[i], hs[j]), 0) + 1
    for (a, b), k in sorted(pairs.items(), key=lambda x: -x[1])[:15]:
        print(f"  {a} + {b}: {k} clashing names")
    print(f"canon hdrclash: {len(multi)} data names declared in more than one header, {len(clash)} with "
          f"differing types")
    return 0


VERSIONS = {f"VERSION_{c}": i for i, c in enumerate("DEFGHIJKL", 1)}  # ultralib's PR/os_version.h


def proto_text(path):
    """A source's text with its dead `#if BUILD_VERSION <op> VERSION_x` branches blanked (line numbers kept):
    the build's version is kmc's -DBUILD_VERSION. Any other #if keeps both branches."""
    want = next((VERSIONS.get(a.split("=", 1)[1]) for a in TOOLCHAINS["kmc"]["cpp"]
                 if a.startswith("-DBUILD_VERSION=")), None)
    ops = {">=": int.__ge__, "<=": int.__le__, ">": int.__gt__, "<": int.__lt__, "==": int.__eq__, "!=": int.__ne__}
    with open(path) as f:
        lines = f.read().split("\n")
    stack, out = [], []  # stack: (known, this branch live) per open #if
    for ln in lines:
        s = ln.strip()
        m = re.match(r"#\s*if\s+BUILD_VERSION\s*(>=|<=|==|!=|>|<)\s*(VERSION_[D-L])\s*$", s)
        if m and want is not None:
            stack.append((True, ops[m.group(1)](want, VERSIONS[m.group(2)])))
        elif re.match(r"#\s*if", s):
            stack.append((False, True))
        elif re.match(r"#\s*else", s) and stack and stack[-1][0]:
            stack[-1] = (True, not stack[-1][1])
        elif re.match(r"#\s*endif", s) and stack:
            stack.pop()
            out.append(ln)
            continue
        live = all(b for _, b in stack)
        out.append(ln if live or s.startswith("#") else "")
    return "\n".join(out)


def library_text(name):
    """The text of libultra's own source file of that name (lib/ultralib/src), white space as single spaces; "" when none."""
    out = []
    for path in glob.glob(os.path.join(ROOT, "lib", "ultralib", "src", "**", name), recursive=True):
        with open(path, encoding="utf-8", errors="replace") as f:
            out.append(" ".join(f.read().split()))
    return " ".join(out)


def proto_scan():
    """Every declaration and definition, for protos and done: decl (name: file, line, text), defs (name:
    the file), multi (declared in more than one file), local (declared in a .c that does not define
    it), twice (declared twice in one file) and after ((name, file, line): a prototype below the
    function's own definition). JPP, OF, STACK, JMETHOD and ALIGNED are the library sources' macros, not functions."""
    decl, defs, defat, texts, parked = {}, {}, {}, {}, set()
    # (?!\s*\(\s*\*): `void (*name)()` declares a pointer, not a function named void
    pat = re.compile(r"^[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)(?!\s*\(\s*\*)\s*\([^;{]*\)\s*;", re.M)
    # a K&R definition's parameter declarations may stand between `)` and `{`
    deff = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{}]*\)\s*(?:[^;{}()]+;\s*)*\{", re.M)
    paths = [os.path.join("src", n) for n in sorted(os.listdir(os.path.join(ROOT, "src"))) if n.endswith(C_EXT)]
    paths += [os.path.join("include", n) for n in sorted(os.listdir(os.path.join(ROOT, "include"))) if n.endswith(".h")]
    for rel in paths:
        text = proto_text(os.path.join(ROOT, rel))
        texts[rel.replace(os.sep, "/")] = text
        for m in pat.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            decl.setdefault(m.group(1), []).append((rel.replace(os.sep, "/"), line, " ".join(m.group(0).split())))
        if rel.endswith(C_EXT):
            for m in deff.finditer(text):
                defs.setdefault(m.group(1), rel.replace(os.sep, "/"))
                defat.setdefault(m.group(1), text.count("\n", 0, m.start()) + 1)
            for m in re.finditer(r'INCLUDE_ASM\("[^"]+", (\w+)\)', text):
                defs.setdefault(m.group(1), rel.replace(os.sep, "/") + " (asm)")
                parked.add(m.group(1))
    macros = ("JPP", "OF", "STACK", "JMETHOD", "ALIGNED")
    multi = [k for k, v in decl.items() if k not in macros and len({p for p, _, _ in v}) > 1]
    twice = [k for k, v in decl.items() if k not in macros and len({p for p, _, _ in v}) < len(v)]
    # a parked definition is not there in the matching build: its callers below still need the line
    after = [(k, p, line) for k, v in decl.items() for p, line, _ in v
             if defs.get(k) == p and line > defat[k] and k not in parked]

    def copied(k, p):  # a definition deff did not read: the file is read again
        if not p.endswith(C_EXT) or p == defs.get(k, "").split(" ")[0]:
            return False
        if any(d == p and " ".join(text.split()) in library_text(os.path.basename(p)) for d, _, text in decl[k]):
            return False
        return k in defs or not re.search(r"^\w[^\n;]*\b" + k + r"\s*\([^;\n]*\)\s*\{", texts[p], re.M)
    local = {k: v for k, v in decl.items() if k not in macros and any(copied(k, p) for p, _, _ in v)}
    return decl, defs, multi, local, twice, after


C_TYPES = {"int": "s32", "signed int": "s32", "unsigned int": "u32", "unsigned": "u32", "short": "s16",
           "unsigned short": "u16", "signed char": "s8", "unsigned char": "u8", "float": "f32", "double": "f64",
           "OSMesg": "void *", "OSPri": "s32", "OSId": "s32", "OSTime": "u64", "OSEvent": "u32",
           "OSYieldResult": "u32"}  # libultra's


def proto_types(text):
    """A declaration's or a definition head's return type and parameter types, names gone and C's own
    type names read as the project's; the parameters are None for K&R's empty list."""
    m = re.match(r"(?:extern\s+)?(.*?)\b\w+\s*\((.*)\)", " ".join(re.sub(r"/\*.*?\*/", "", text).split()))
    if not m:
        return None

    def one(p, named):
        p = re.sub(r"\b(struct|const|volatile|register|static)\b", " ", p)
        if "(" in p:  # a function pointer, its own name gone, each `*` spaced alike
            return " ".join(re.sub(r"\s*\*", " *", re.sub(r"\(\s*\*\s*\w*\s*\)", "(*)", p)).split()).replace("( *)", "(*)")
        stars = p.count("*") + p.count("[")  # a parameter's array is a pointer
        words = re.sub(r"\[[^\]]*\]|\*", " ", p).split()
        if named and len(words) > 1 and words[-1] not in ("char", "short", "int", "long", "float", "double"):
            words.pop()
        name = " ".join(words)
        return C_TYPES.get(name, name) + " *" * stars
    raw, args, depth, cur = m.group(2).strip(), [], 0, ""
    if not raw:
        return one(m.group(1), False), None
    for c in raw + ",":
        if c == "," and depth == 0:
            args.append(one(cur, True))
            cur = ""
        else:
            depth += (c == "(") - (c == ")")
            cur += c
    return one(m.group(1), False), [] if args == ["void"] else args


def proto_differ(decl, defs):
    """Each declaration whose types differ from its definition's: (soft, file, line, text, path, head);
    soft when all that differs is a typed pointer written void *. K&R's empty list has no types to
    compare, and a K&R definition is left to its own file's compile."""
    found, seen = [], set()
    deff = re.compile(r"^[A-Za-z_][^\n;{}()]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)
    for path in sorted({defs[k] for k in decl if defs.get(k, "").endswith(C_EXT)}):
        text = proto_text(os.path.join(ROOT, path))
        for m in deff.finditer(text):
            k = m.group(1)
            if k not in decl or k in seen or m.group(0).startswith('extern "C++"'):
                continue
            seen.add(k)
            have = proto_types(m.group(0).rstrip("{ \n"))
            for p, line, t in decl[k]:
                want = proto_types(t)
                if not have or not want:
                    continue
                wrong = [(have[0], want[0])]
                if None not in (have[1], want[1]):
                    wrong += list(zip(have[1], want[1]))
                    if len(have[1]) != len(want[1]):
                        wrong.append((str(len(have[1])), str(len(want[1]))))
                wrong = [(a, b) for a, b in wrong if a != b]
                if wrong:
                    soft = all("void *" in (a, b) and a.endswith("*") and b.endswith("*") for a, b in wrong)
                    found.append((soft, p, line, t, path, " ".join(m.group(0).split())))
    return found


def protos():
    """Each function declared in more than one file, or copied into a .c that does not define it, or
    declared twice in one file, or below its own definition, or differing from its definition (done's
    counts): its declarations, file:line, and the src file that defines it."""
    decl, defs, multi, local, twice, after = proto_scan()
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    for k in sorted(multi):
        print(f"{k}  defined in {defs.get(k, '?')}")
        for p, line, text in decl[k]:
            print(f"    {p}:{line}: {text}")
    print(f"canon protos: {len(multi)} functions declared in more than one file")
    with open(os.path.join(ROOT, "build", "protos_local.txt"), "w") as f:
        for k in sorted(local):
            for p, line, text in local[k]:
                f.write(f"{k}\t{defs.get(k, '?')}\t{p}:{line}\t{text}\n")
    print(f"canon protos: {len(local)} functions declared in a .c that does not define them "
          f"(build/protos_local.txt)")
    for k in sorted(twice):
        print(f"canon protos: twice: {k}: " + ", ".join(f"{p}:{line}" for p, line, _ in decl[k]))
    print(f"canon protos: {len(twice)} functions declared twice in one file")
    for k, p, line in sorted(after):
        print(f"canon protos: after: {p}:{line}: {k}")
    print(f"canon protos: {len(after)} prototypes below their own definition")
    found = proto_differ(decl, defs)
    for soft, p, line, t, path, head in sorted(found):
        print(f"canon protos: {'void *: ' if soft else ''}{p}:{line}: {t}  <>  {path}: {head}")
    soft = sum(1 for f in found if f[0])
    print(f"canon protos: {len(found) - soft} declarations differ from their definition, {soft} more only "
          f"write a typed pointer as void *")
    with open(os.path.join(ROOT, "build", "protos_oneproto.txt"), "w") as f:  # a first list for oneproto
        for k in sorted(local):
            home = defs.get(k, "?")
            stem = os.path.splitext(os.path.basename(home.split(":")[0]))[0]
            header = "boot_api.h" if k.endswith("_boot") or segment_of(stem) == "boot" else None
            if header:
                f.write(f"{header}\t{local[k][0][2]}\n")
    return 0


def nonmatching(log=None):
    """Every src file through cpp and cc1 with NON_MATCHING, as check compiles it: a parked block's
    C and externs reach no other build, so nothing else sees them break. LOG gets every error."""
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    work = tempfile.mkdtemp(prefix="canon_nm_", dir=os.path.join(ROOT, "build"))
    bad, names, errors = 0, sorted(n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith(C_EXT)), []
    implicit = {}

    def one(n):  # (compiled, the compiler's text): each file has its own .i and .s, three run at once
        tc = toolchain_for(stem_of(n))
        ifile, sout = os.path.join(work, stem_of(n) + ".i"), os.path.join(work, stem_of(n) + ".s")
        rc, out, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
                            "-D__GNUC__=2", "-DNON_MATCHING", os.path.join(ROOT, "src", n), ifile])
        if not rc:
            lf(ifile)
            rc, out, err = cc1(ifile, sout, tc=tc if tc.get("cxx") else {**tc, "cflags": tc["cflags"] + ["-Wimplicit"]})
        return not rc and os.path.exists(sout), err
    try:
        if names:
            toolchain_for(stem_of(names[0]))  # its table read once, before the threads
        with ThreadPoolExecutor(3) as pool:
            results = list(pool.map(one, names))
        for n, (ok, err) in zip(names, results):
            for k in re.findall(r"implicit declaration of function `(\w+)'", err):
                implicit.setdefault(k, set()).add(n)
            if not ok:
                bad += 1
                lines = [x for x in err.strip().splitlines() if "warning:" not in x and "In function" not in x
                         and "In file included from" not in x and "At top level" not in x and not x.startswith(" ")]
                print(f"{n}: {(lines or ['?'])[0][:150]}", flush=True)
                errors += lines
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if log:
        with open(log, "w") as f:
            f.write("".join(x + "\n" for x in errors))
    print(f"canon nonmatching: {bad} of {len(names)} files do not compile with NON_MATCHING")
    print(f"canon nonmatching: {len(implicit)} functions called with no declaration in scope"
          + "".join(f"; {k} ({' '.join(sorted(v))})" for k, v in sorted(implicit.items())))
    return 1 if bad else 0


def tablecalls(fix=False):
    """Every C call with no arguments, `TABLE[...]();` or `func();`, where the game's a0-a2 are still the
    caller's at the jump and the callee reads them on its way in, itself or through the calls it makes
    with them left in place: the C drops an argument the game passes. A scan in address order to the
    first call, branches or not, so a read after that call in another arm is not seen."""
    insn = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]+)\s+[0-9A-F]+\s*\*/\s+(\S+)\s*(.*)$")
    nodest = ("sb", "sh", "sw", "swl", "swr", "beq", "bne", "beql", "bnel", "blez", "bgtz", "bltz", "bgez", "beqz",
              "bnez", "beqzl", "bnezl", "blezl", "bgtzl", "bltzl", "bgezl", "jr", "jalr", "mult", "multu", "div",
              "divu", "mtc1", "swc1", "sdc1")
    regs = ("a0", "a1", "a2")
    files = {}
    for dp, _, fn in os.walk(os.path.join(ROOT, "asm")):
        for n in fn:
            if n.endswith(".s") and not n.endswith((".rodata.s", ".data.s")):
                files.setdefault(stem_of(n), os.path.join(dp, n))
    bodies = {}

    def body(name):
        if name not in bodies:
            lines, on = [], False
            if name in files:
                with open(files[name], encoding="utf-8", errors="replace") as f:
                    for ln in f:
                        if ln.startswith("glabel " + name):
                            on = True
                        elif ln.startswith("endlabel"):
                            on = False
                        elif on:
                            m = insn.match(ln)
                            if m:
                                lines.append((m.group(2), m.group(3).split("/*")[0].strip()))
            bodies[name] = lines
        return bodies[name]

    def operands(op, args):  # (the register written, the registers read)
        r = re.findall(r"\$([a-z0-9]+)", args)
        return (None, r) if op in nodest or not r else (r[0], r[1:])

    def reads(name, depth=4):  # of a0-a2, what name reads before writing, in address order to its first call
        written, read, lines = set(), set(), body(name)
        for i, (op, args) in enumerate(lines):
            d, s = operands(op, args)
            read |= {a for a in regs if a in s and a not in written}
            if d in regs:
                written.add(d)
            if op in ("jal", "jalr"):
                if i + 1 < len(lines):  # the delay slot runs first
                    d2, s2 = operands(*lines[i + 1])
                    read |= {a for a in regs if a in s2 and a not in written}
                    if d2 in regs:
                        written.add(d2)
                if op == "jal" and depth:  # a0-a2 left in place go on to the callee, as snd_set_aux_fx's a0 does
                    read |= {a for a in reads(args.strip(), depth - 1) if a not in written}
                break
        return read

    def live_at(lines, op_wanted, target=None):  # of a0-a2, what the caller leaves in place up to that jump
        written = set()
        for i, (op, args) in enumerate(lines):
            d = operands(op, args)[0]
            if op == op_wanted and (target is None or args.strip() == target):
                if i + 1 < len(lines) and operands(*lines[i + 1])[0] in regs:
                    written.add(operands(*lines[i + 1])[0])
                return [a for a in regs if a not in written]
            if op in ("jal", "jalr"):
                written.update(regs)
            elif d in regs:
                written.add(d)
        return []

    tables, cur = {}, None
    for n in sorted(os.listdir(os.path.join(ROOT, "asm", "data"))):
        if n.endswith(".s"):
            with open(os.path.join(ROOT, "asm", "data", n), encoding="utf-8", errors="replace") as f:
                for ln in f:
                    m = re.match(r"dlabel (\S+)", ln)
                    if m:
                        cur = tables.setdefault(m.group(1), [])
                    elif ln.startswith("enddlabel"):
                        cur = None
                    elif cur is not None:
                        m = re.search(r"\.word\s+(\w+)", ln)
                        if m and not m.group(1).startswith("0x"):
                            cur.append(m.group(1))
    head = re.compile(r"^(?:static\s+)?[A-Za-z_][\w \*]*?\b(\w+)\(([^;{]*)\)\s*\{\s*$")
    table_call = re.compile(r"(\w+)\[[^;]*\]\(([^;]*)\);")
    direct_call = re.compile(r"^\s*(?:return\s+)?(?:[\w>.\[\]-]+\s*=\s*)?(?:if \()?(\w+)\((.*?)\)\)?;?\s*(?:\{\s*)?$")
    found, rows = 0, {}
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not n.endswith(C_EXT):
            continue
        func = params = None
        with open(os.path.join(ROOT, "src", n), encoding="utf-8", errors="replace") as f:
            for k, ln in enumerate(f, 1):
                m = head.match(ln)
                if m:
                    func, params, at = m.group(1), m.group(2), k
                    continue
                if not func or not body(func):
                    continue
                m = table_call.search(ln)
                passed = 0
                if m:
                    live, targets, kind = live_at(body(func), "jalr"), set(tables.get(m.group(1), [])), m.group(1)
                    passed = 0 if not m.group(2).strip() else m.group(2).count(",") + 1
                else:
                    m = direct_call.match(ln)
                    if not m or m.group(1) not in files:
                        continue
                    live, targets, kind = live_at(body(func), "jal", m.group(1)), {m.group(1)}, m.group(1)
                    depth, passed = 0, 1 if m.group(2).strip() else 0
                    for c in m.group(2):
                        depth += (c == "(") - (c == ")")
                        passed += c == "," and depth == 0
                used = sorted({a for t in targets for a in reads(t)} & set(regs[passed:]) & set(live))
                if used:
                    found += 1
                    print(f"{n}:{k}: {func}({params}) -> {kind}: passes {passed}, reads {','.join(used)}", flush=True)
                    rows.setdefault(n, []).append((at, k, params, passed, regs.index(used[-1]) + 1))
    print(f"canon tablecalls: {found} calls drop what the callee reads from a0-a2 the game left in place")
    if fix:
        for n, todo in rows.items():
            path = os.path.join(ROOT, "src", n)
            with open(path, newline="") as f:
                lines = f.read().split("\n")
            for at, k, params, passed, count in todo:
                if params.strip() == "void":
                    print(f"canon tablecalls: {n}:{k}: a (void) caller, for the hand")
                    continue
                names = [p.split()[-1].lstrip("*") for p in params.split(",")]
                extra = [f"arg{i}" for i in range(len(names), count)]
                if extra:
                    lines[at - 1] = lines[at - 1].replace(f"({params})", "(" + ", ".join(
                        [params] + [f"s32 {x}" for x in extra]) + ")")
                more = ", ".join((names + extra)[passed:count])
                if passed:
                    lines[k - 1] = re.sub(r"\)\s*;", ", " + more + ");", lines[k - 1], count=1)
                else:
                    lines[k - 1] = re.sub(r"\(\)", "(" + more + ")", lines[k - 1], count=1)
            with open(path, "w", newline="") as f:
                f.write("\n".join(lines))
    return 0


def oneproto(list_path):
    """Each LIST line, HEADER<tab>DECLARATION: every declaration of that function is deleted from src/
    and include/, and DECLARATION goes above HEADER's closing #endif. A declaration whose trailing
    comment runs onto the next line is left and reported, for the hand."""
    wanted = []
    with open(list_path) as f:
        for row in f:
            if row.strip():
                header, text = row.rstrip("\n").split("\t", 1)
                wanted.append((header, text, re.search(r"(\w+)\s*\(", text).group(1)))
    if not wanted:  # an empty name list would match every `word(...);` at column 0
        print(f"canon oneproto: {list_path} is empty, nothing to do")
        return 0
    paths = [os.path.join("src", n) for n in sorted(os.listdir(os.path.join(ROOT, "src"))) if n.endswith(C_EXT)]
    paths += [os.path.join("include", n) for n in sorted(os.listdir(os.path.join(ROOT, "include"))) if n.endswith(".h")]
    names = "|".join(n for _, _, n in wanted)
    pat = re.compile(r"^[A-Za-z_][\w \*]*?\b(" + names + r")(?!\s*\(\s*\*)\s*\([^;{]*\)\s*;[^\n]*\n", re.M)
    gone, notes = 0, {}
    for rel in paths:
        path = os.path.join(ROOT, rel)
        with open(path, newline="") as f:
            text = f.read()

        def drop(m):
            nonlocal gone
            tail = m.group(0).split(";", 1)[1]
            if tail.count("/*") > tail.count("*/"):
                print(f"canon oneproto: left {m.group(1)} in {rel}: its comment runs on")
                return m.group(0)
            gone += 1
            if tail.strip():
                notes.setdefault(m.group(1), tail.strip())
            return ""
        out = pat.sub(drop, text)
        if out != text:
            with open(path, "w", newline="") as f:
                f.write(out)
    for header, decl, name in wanted:
        path = os.path.join(ROOT, "include", header)
        with open(path, newline="") as f:
            text = f.read()
        at = text.rindex("#endif")
        if name in notes and "/*" not in decl:
            decl += " " + notes[name]
        with open(path, "w", newline="") as f:
            f.write(text[:at].rstrip("\n") + "\n" + decl + "\n\n" + text[at:])
    print(f"canon oneproto: {gone} declarations deleted, {len(wanted)} written")
    return 0


def fake_key(rest):
    """A FAKE mark's key: the text after FAKE on its line, without the comment's end, leading
    punctuation or repeated spaces, cut to 60 characters."""
    rest = rest.split("*/")[0]
    return " ".join(rest.lstrip(":,. ").split())[:60]


def fake_mark_keys():
    """Counter of (<folder>/<file>, fake_key) for every FAKE in src/*.c and include/*.h, as done counts them."""
    import collections
    marks = collections.Counter()
    for folder, ext in (("src", C_EXT), ("include", ".h")):
        for n in sorted(os.listdir(os.path.join(ROOT, folder))):
            if n.endswith(ext):
                with open(os.path.join(ROOT, folder, n), encoding="utf-8", errors="replace") as f:
                    for ln in f:
                        for rest in ln.split("FAKE")[1:]:
                            marks[(folder + "/" + n, fake_key(rest))] += 1
    return marks


def fake_kept(marks):
    """How many of the tree's FAKE marks canon-decompilation-tools/fake_kept.txt keeps, and its lines
    that keep nothing (a mark of a kind the previous decomps
    keep counts as met when cited). A line without a precedent is refused."""
    import collections
    path = os.path.join(ROOT, "canon-decompilation-tools", "fake_kept.txt")
    if not os.path.exists(path):
        return 0, []
    left, kept, stale = collections.Counter(marks), 0, []
    with open(path, encoding="utf-8") as f:
        for n, line in enumerate(f, 1):
            if not line.strip() or line.startswith("#"):
                continue
            cols = [c.strip() for c in line.split(" | ")]
            if len(cols) < 4 or not re.search(r"\S+-decomp\s+\S+:\d+", cols[2]):
                stale.append(f"line {n} refused: no precedent `<decomp> <file>:<line>` in column 3")
                continue
            key = (cols[0], fake_key(cols[1]))
            if left[key] > 0:
                left[key] -= 1
                kept += 1
            else:
                stale.append(f"line {n} matches no FAKE mark in the tree: {cols[0]} | {cols[1][:40]}")
    return kept, stale


def done_data(src):
    """(all rodata bytes, rodata bytes still assembly, INCLUDE_RODATA pieces, `data` subsegment bytes,
    [(bin name, bytes)]) from re2.us.yaml, asm/data and SRC's INCLUDE_RODATA lines."""
    import bisect
    with open(os.path.join(ROOT, "re2.us.yaml")) as f:
        yaml = f.read()
    starts = sorted({int(x, 16) for x in re.findall(r"^\s*(?:start:\s*|- \[|- \{ *start:\s*)(0x[0-9A-Fa-f]+)", yaml, re.M)})
    subs = [("0x" + o, k, n) for o, k, n in yaml_rows(yaml) if k]

    def end(a):
        k = bisect.bisect_right(starts, a)
        return starts[k] if k < len(starts) else a
    ro_all = sum(end(int(a, 16)) - int(a, 16) for a, kind, _ in subs if kind in (".rodata", ".data"))
    dat = sum(end(int(a, 16)) - int(a, 16) for a, kind, _ in subs if kind == "data")
    bins = [(n, end(int(a, 16)) - int(a, 16)) for a, kind, n in subs if kind in ("bin", "textbin", "rodatabin")]
    pieces = rodata_pieces()
    names = re.findall(r"INCLUDE_RODATA\(\s*\"[^\"]*\"\s*,\s*(\w+)\s*\)", src)
    lost = [n for n in names if n not in pieces]
    if lost:  # it would read as 0 bytes, that is as done
        print(f"canon done: {len(lost)} INCLUDE_RODATA names have no piece in asm/data, the rodata figure is too "
              f"high (re-split): {' '.join(lost[:8])}")
    ro_asm = sum(pieces[n][2] for n in names if n in pieces)
    return ro_all, ro_asm, len(names), dat, bins


_RODATA_PIECES = None


def rodata_pieces():
    """{label: (ROM offset, vaddr, size, subsegment)} for every dlabel of asm/data/*.rodata.s and of the `data`
    subsegments' .data.s: the
    size runs from the label's first line to the next label or the subsegment's end, so a pad before an aligned
    label is its piece's, as splat's .s has it. done_data and datac read it."""
    global _RODATA_PIECES
    if _RODATA_PIECES is None:
        import bisect
        with open(os.path.join(ROOT, "re2.us.yaml")) as f:
            yaml = f.read()
        starts = sorted({int(x, 16) for x in re.findall(r"^\s*(?:start:\s*|- \[|- \{ *start:\s*)(0x[0-9A-Fa-f]+)", yaml, re.M)})
        pieces = {}
        plain = {n + ".data.s" for n in re.findall(r"- \[0x[0-9A-Fa-f]+, data, (\w+)\]", yaml)}
        for n in sorted(os.listdir(os.path.join(ROOT, "asm", "data"))):
            if not n.endswith(".rodata.s") and n not in plain:
                continue
            with open(os.path.join(ROOT, "asm", "data", n), encoding="utf-8", errors="replace") as f:
                labels = re.findall(r"^dlabel (\w+)\n(?:.*\n)*?\s*/\* ([0-9A-F]+) ([0-9A-F]{8})\b", f.read(), re.M)
            seg_end = None
            for k, (lab, off, va) in enumerate(labels):
                a = int(off, 16)
                if seg_end is None:
                    i = bisect.bisect_right(starts, a)
                    seg_end = starts[i] if i < len(starts) else a
                nxt = int(labels[k + 1][1], 16) if k + 1 < len(labels) else seg_end
                pieces[lab] = (a, int(va, 16), nxt - a, n.split(".")[0])
        _RODATA_PIECES = pieces
    return _RODATA_PIECES


_DATAC_PIECES = None  # rodata_pieces() with the types= file's cuts and merges, while datac runs
_DATAC_LINES = {}  # asm/data's directives by ROM offset, per subsegment


def datac_layout(given, decl_index, types):
    """rodata_pieces() with GIVEN's changes: ({label: piece}, {piece it is cut from: [new labels]}, {merged label: the
    object that holds it}). GIVEN is the types= file's text; a declared `D_ADDR_SEG` that is no label cuts the
    piece holding ADDR; `merge NAME` gives NAME every label inside its declared size."""
    pieces, cuts, inside, gone = dict(rodata_pieces()), {}, {}, []
    order = sorted(pieces.items(), key=lambda kv: kv[1][0])
    headers = {m[0]: (int(m[1], 0), m[2]) for m in re.findall(r"^header (\w+) (\w+) (.*)$", given, re.M)}
    for name in sorted(set(decl_index) | set(headers)):
        m = re.fullmatch(r"D_([0-9A-F]{8})_(\w+)", name)
        if name in pieces or not m:
            continue
        va = int(m.group(1), 16)
        for lab, (off, v, size, sub) in order:
            if v < va < v + size and (lab.endswith("_" + m.group(2)) or segment_of(sub) == m.group(2)):
                own = [lab] + cuts.get(lab, [])
                last = max((x for x in own if pieces[x][1] < va), key=lambda x: pieces[x][1])
                o2, v2, s2, _ = pieces[last]
                pieces[last] = (o2, v2, va - v2, sub)
                pieces[name] = (o2 + va - v2, va, v2 + s2 - va, sub)
                cuts.setdefault(lab, []).append(name)
                cuts[lab].sort(key=lambda x: pieces[x][1])
                break
        else:
            gone.append(name)
    for name in re.findall(r"^(?:merge|header) (\w+)", given, re.M):
        if name not in pieces:
            gone.append(name)
            continue
        if name not in decl_index and name not in headers:
            sys.exit(f"canon datac: merge {name}: no declaration")
        if name in headers:
            want = headers[name][0]
            datac_take(pieces, inside, name, want)
            types["header " + name] = headers[name][1]
            continue
        kind, base, stars, dims, head = datac_kind(name, decl_index[name][0][1], types)
        if kind is None:
            sys.exit(f"canon datac: merge {name}: {base}")
        if dims.startswith("[]"):  # only its declaration wins; the piece keeps its length
            continue
        try:
            want = datac_size(datac_node(head.replace("(*" + name, "(*x", 1) if "(*" + name in head else
                                         re.sub(r"\b" + name + r"\b", "x", head), types))[0]
        except ValueError as e:
            sys.exit(f"canon datac: merge {name}: {e}")
        datac_take(pieces, inside, name, want)
    for name in re.findall(r"^pad (\w+)", given, re.M):  # its zeros end the object before it
        if name not in pieces:
            gone.append(name)
            continue
        o, v, s, sub = pieces[name]
        prev = max((x for x, p in pieces.items() if p[3] == sub and p[0] < o and x not in inside), key=lambda x: pieces[x][0])
        o2, v2, s2, _ = pieces[prev]
        pieces[prev] = (o2, v2, o + s - o2, sub)
        inside[name] = prev
    if gone:
        print(f"canon datac: {len(set(gone))} names of the types= file are in no piece (in C already): "
              + ", ".join(sorted(set(gone))))
    return pieces, cuts, inside


def datac_take(pieces, inside, name, want):
    """PIECES with NAME's piece grown over every label inside its WANT bytes; those go in INSIDE."""
    off, va, size, sub = pieces[name]
    end = off + size
    for lab, (o, v, s, sub2) in pieces.items():
        if sub2 == sub and off < o < off + want:
            inside[lab] = name
            end = max(end, o + s)
    if end < off + want:
        sys.exit(f"canon datac: {name}: 0x{want:X} bytes, its pieces hold 0x{end - off:X}")
    pieces[name] = (off, va, end - off, sub)


def datac_const(expr, types):
    """The value of a size EXPR of numbers, #define and enum names, or None."""
    expr = re.sub(r"\bsizeof\s*\(\s*(\w+)\s*\)", lambda m: str(types.get("sizeof " + m.group(1), (m.group(0),))[0]), expr)
    for _ in range(8):
        new = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: types.get("value " + m.group(0), m.group(0)), expr)
        if new == expr:
            break
        expr = new
    if not re.fullmatch(r"(?:0[xX][0-9A-Fa-f]+|\d+|[-+*/()\s])+", expr):
        return None
    try:
        return eval(expr.replace("/", "//"), {"__builtins__": {}})
    except (SyntaxError, ZeroDivisionError):
        return None


def datac_members(body):
    """The member statements of a struct BODY, nested blocks whole."""
    body = re.sub(r"/\*.*?\*/|//[^\n]*", " ", body, flags=re.S)
    out, depth, cur = [], 0, ""
    for c in body:
        depth += (c == "{") - (c == "}")
        if c == ";" and depth == 0:
            out.append(" ".join(cur.split()))
            cur = ""
        else:
            cur += c
    return [x for x in out if x]


def datac_types(texts):
    """What the headers and .c files define, for datac's reading: {type: its one-line typedef}, {"struct T": members},
    {"kind T": "union"} and {"value NAME": text} for plain #define and enum names."""
    types = {}
    for p, t in texts.items():
        for m in re.finditer(r"^typedef\b[^;{}]*;", t, re.M):
            d = " ".join(m.group(0).split())
            k = re.search(r"\(\s*\*\s*(\w+)\s*\)", d) or re.search(r"(\w+)\s*\(", d) or \
                re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;$", d)
            if k:
                types.setdefault(k.group(1), d)
        for m in re.finditer(r"^(typedef )?(struct|union)\b\s*(\w*)[^{;()]*\{", t, re.M):
            depth, k = 1, m.end()
            while depth and k < len(t):
                depth += (t[k] == "{") - (t[k] == "}")
                k += 1
            tail = re.match(r"\s*(?:/\*.*?\*/\s*)?(\w*)\s*;", t[k:], re.S)
            for name in {m.group(3), tail.group(1) if tail and m.group(1) else ""} - {""}:
                types["struct " + name] = t[m.end():k - 1]
                if m.group(2) == "union":
                    types["kind " + name] = "union"
        plain = re.sub(r"/\*.*?\*/|//[^\n]*", " ", t, flags=re.S)
        for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+([-+*/() \w]+)$", plain, re.M):
            types.setdefault("value " + m.group(1), "(" + m.group(2).strip() + ")")
        for m in re.finditer(r"\benum\b\s*\w*\s*\{([^{}]*)\}", plain):
            last = "-1"
            for part in filter(None, (x.strip() for x in m.group(1).split(","))):
                nm, eq, v = (x.strip() for x in part.partition("="))
                last = f"({v})" if eq else f"({last} + 1)"
                if re.fullmatch(r"\w+", nm):
                    n = datac_const(last, types)
                    last = str(n) if n is not None else last
                    types.setdefault("value " + nm, last)
    return types


DATAC_BASIC = {"s8": (1, True), "u8": (1, False), "char": (1, True), "s16": (2, True), "u16": (2, False),
               "s32": (4, True), "u32": (4, False), "s64": (8, True), "u64": (8, False), "f32": (4, None),
               "f64": (8, None), "long": (4, True)}


def datac_float(raw):
    """The shortest decimal that gives RAW's bits back (4 bytes: an f32 with `f`, 8: an f64), or None for a NaN or
    an infinity (C has no literal for them)."""
    import math
    import struct
    if len(raw) == 8:
        x = struct.unpack(">d", raw)[0]
        text = repr(x)
    else:
        x = struct.unpack(">f", raw)[0]
        text = next(t for t in (f"{x:.{k}g}" for k in range(1, 10)) if struct.pack(">f", float(t)) == raw)
    if not math.isfinite(x):
        return None
    if "e" not in text and "." not in text:
        text += ".0"
    return text + ("f" if len(raw) == 4 else "")


def datac_string(raw):
    """RAW as one C string literal: printable ASCII as it is, \\n \\t \\" \\\\ escaped, any other byte octal."""
    out = []
    for k, b in enumerate(raw):
        c = chr(b)
        if c == "\n":
            out.append("\\n")
        elif c == "\t":
            out.append("\\t")
        elif c in "\"\\":
            out.append("\\" + c)
        elif c == "?" and k and raw[k - 1] == ord("?"):
            out.append("\\?")  # no trigraph
        elif 0x20 <= b < 0x7F:
            out.append(c)
        else:
            out.append(f"\\{b:03o}")
    return '"' + "".join(out) + '"'


def datac_decls(names, texts):
    """{name: [(path, declaration)]}: the file-scope or block-scope `extern` statements in TEXTS ({path: text})
    that declare one of NAMES, read in one pass."""
    out = {}
    for p, t in texts.items():
        for m in re.finditer(r"^[ \t]*(extern\b[^;{}#]*;)", t, re.M):
            for w in set(re.findall(r"\w+", re.sub(r"/\*.*?\*/|//[^\n]*", "", m.group(1)))) & names:
                out.setdefault(w, []).append((p, m.group(1)))
    return out


def datac_written(texts):
    """Names the code writes: a C assignment, `++` or `--` on the name (subscripts and members between), or a
    store to `%lo(NAME)` in a function's .s. ovl001's one .rodata subsegment holds variables (the game writes
    363 of its 2,150 labels), so `const` is only for what nothing writes."""
    c = "\n".join(re.sub(r"/\*.*?\*/|//[^\n]*", "", t, flags=re.S) for p, t in texts.items() if p.endswith(C_EXT))
    out = set(re.findall(r"\b([A-Za-z_]\w*)(?:\s*\[[^\]=;]*\])*(?:\s*(?:\.|->)\s*\w+(?:\s*\[[^\]=;]*\])*)*\s*"
                         r"(?:[-+*/%|&^]|<<|>>)?=(?!=)", c))
    out |= set(re.findall(r"(?:\+\+|--)\s*([A-Za-z_]\w*)", c))
    out |= set(re.findall(r"\b([A-Za-z_]\w*)(?:\s*\[[^\]]*\])*(?:\.\w+)*\s*(?:\+\+|--)", c))
    for kind in ASM_DIRS:
        top = os.path.join(ROOT, "asm", kind)
        for d in os.listdir(top) if os.path.isdir(top) else []:
            if os.path.isdir(os.path.join(top, d)):
                for n in os.listdir(os.path.join(top, d)):
                    with open(os.path.join(top, d, n), encoding="utf-8", errors="replace") as f:
                        out |= set(re.findall(r"\b(?:sb|sh|sw|sd|swc1|sdc1)\s+\$\w+, %lo\((\w+)\)", f.read()))
    return out


def datac_scope(text):
    """(names written before `(`, names written before `[`, every name) in TEXT: how a pointer table's
    targets are declared in the scope a file sees."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    return (set(re.findall(r"\b(\w+)\s*\(", text)), set(re.findall(r"\b(\w+)\s*\[", text)),
            set(re.findall(r"\w+", text)))


def datac_kind(name, decl, types):
    """What NAME's declaration DECL makes of it: (kind, base, stars, dims, definition head) or (None, reason).
    KIND is num (a basic type) or ptr (`T *`, a function pointer, a pointer typedef); the head is the declaration
    as written without `extern` (a plain variable, as the game's code reads it); TYPES the headers' typedefs."""
    d = " ".join(re.sub(r"/\*.*?\*/|//[^\n]*", "", decl).split())
    if re.search(r"\bconst\b", d):
        return None, "const"
    head = d[len("extern "):-1]
    d = " ".join(re.sub(r"\bvolatile\b", "", d).split())
    m = re.match(r"extern ((?:\w+ )*?\w+) ?\(\*" + name + r"((?:\[[^\]]*\])*)\)\((.*)\);$", d)
    if m:
        return ("ptr", m.group(1), 1, m.group(2), head)
    m = re.match(r"extern ((?:(?:unsigned|signed) )*)(\w+) ?(\**) ?" + name + r" ?((?:\[[^\]]*\] ?)*);$", d)
    if not m:
        return None, "declaration not read | " + d
    quals, tname, stars, dims = m.group(1).split(), m.group(2), m.group(3), m.group(4).replace(" ", "")
    tname = C_TYPES.get(" ".join(quals + [tname]), tname)
    if stars:
        return ("ptr", tname, len(stars), dims, head)
    base, seen = tname, set()
    while base not in DATAC_BASIC and base in types and base not in seen:  # a typedef of a typedef
        seen.add(base)
        t = types[base]
        if re.match(r"typedef [^;(]*\(\s*\*\s*" + base + r"\s*\)", t):
            return ("ptr", tname, 0, dims, head)
        m2 = re.match(r"typedef ((?:\w+ )*\w+) " + base + r";$", t)
        if not m2:
            break
        base = C_TYPES.get(m2.group(1), m2.group(1))
    if "struct " + base in types or "sizeof " + base in types or base == "Gfx":
        return ("struct", base, 0, dims, head)
    if base not in DATAC_BASIC:
        return None, "type | " + base
    return ("num", base, 0, dims, head)


def datac_node(decl, types, seen=()):
    """The layout of one member or type DECL, `T *name[2]` without its `;`: ("num", base), ("ptr",),
    ("arr", count, node) or ("struct", [(offset, node)], size, align). ValueError with the reason when it is not
    readable."""
    d = " ".join(decl.split())
    nest = re.fullmatch(r"(struct|union)\b\s*\w*\s*\{(.*)\}\s*\w*\s*((?:\[[^\]]*\]\s*)*)", d)
    m = None if nest else re.fullmatch(r"(?:struct |union )?[\w ]+?[ *]*\(\s*\*\s*\w+\s*((?:\[[^\]]*\]\s*)*)\)\s*\(.*\)", d)
    if nest:
        node, dims = datac_block(nest.group(2), nest.group(1) == "union", types, seen), nest.group(3)
    elif m:
        node, dims = ("ptr",), m.group(1)
    else:
        m = re.fullmatch(r"((?:(?:unsigned|signed|struct|union|const|volatile) )*)(\w+)\s*(\**)\s*\w+\s*((?:\[[^\]]*\]\s*)*)", d)
        if not m:
            raise ValueError("a member not read | " + d)
        dims, base = m.group(4), m.group(2)
        base = C_TYPES.get((re.sub(r"\b(struct|union|const|volatile)\b", "", m.group(1)) + base).strip(), base)
        while base not in DATAC_BASIC and "struct " + base not in types and "sizeof " + base not in types and base in types:
            m2 = re.match(r"typedef ((?:\w+ )*\w+) " + base + r";$", types[base])
            if not m2:
                if re.match(r"typedef [^;(]*\(\s*\*\s*" + base + r"\s*\)", types[base]):
                    base = None
                break
            base = C_TYPES.get(m2.group(1), m2.group(1))
        if m.group(3) or base is None:
            node = ("ptr",)
        elif base in DATAC_BASIC:
            node = ("num", base)
        elif "sizeof " + base in types:
            node = ("opaque", base, *types["sizeof " + base])
        elif "struct " + base in types and base not in seen:
            node = datac_block(types["struct " + base], "kind " + base in types, types, seen + (base,))
        else:
            raise ValueError("type | " + base)
    for n in reversed(re.findall(r"\[([^\]]*)\]", dims)):
        count = datac_const(n, types)
        if count is None:
            raise ValueError("a size not read | [" + n + "]")
        node = ("arr", count, node)
    return node


DATAC_SHORT = False


def datac_block(body, union, types, seen):
    """The node of a struct or union BODY: ("struct", [(offset, node)], size, align) or ("union", [(name, node)],
    size, align)."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    if "#" in text or re.search(r"\w\s*:\s*\w", text):
        raise ValueError("a struct with a bitfield or #if")
    at, align, fields = 0, 1, []
    for stmt in datac_members(body):
        parts = [stmt]
        if "{" not in stmt and "(" not in stmt and "," in stmt:  # `s16 x, y;`
            first, *rest = (x.strip() for x in stmt.split(","))
            kind = re.match(r"(.*?\w)[ *]+\w+\s*(?:\[[^\]]*\]\s*)*$", first).group(1)
            parts = [first] + [kind + " " + x for x in rest]
        for part in parts:
            sub = datac_node(part, types, seen)
            size, al = datac_size(sub)
            if union:
                nm = re.search(r"\(\s*\*\s*(\w+)", part.rsplit("}", 1)[-1]) or \
                    re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", part.rsplit("}", 1)[-1])
                fields.append((nm.group(1) if nm else "", sub))
                at, align = max(at, size), max(align, al)
                continue
            at = (at + al - 1) // al * al
            fields.append((at, sub))
            at, align = at + size, max(align, al)
    pad = re.search(r"\bpad\w*\s*$", (datac_members(body) or [""])[-1]) is not None
    return ("union" if union else "struct", fields, (at + align - 1) // align * align, align, pad)


def datac_size(node):
    """(bytes, alignment) of a datac_node."""
    if node[0] == "num":
        return (DATAC_BASIC[node[1]][0],) * 2
    if node[0] == "ptr":
        return 4, 4
    if node[0] == "opaque":
        return node[2], node[3]
    if node[0] == "arr":
        size, al = datac_size(node[2])
        return size * node[1], al
    return node[2], node[3]


def datac_text(node, raw, off, syms, scope):
    """RAW's bytes from OFF as NODE's initializer, on one line; ValueError with the reason."""
    size = datac_size(node)[0]
    if node[0] == "opaque":
        if any(raw[off:off + size]):
            raise ValueError(f"a {node[1]} that is not zero")
        return "{ 0 }"
    if node[0] == "num" and any(off - 4 < k < off + size for k in syms):
        raise ValueError(f"an address in a {node[1]} member")
    if node[0] in ("num", "ptr"):
        vals, why = datac_values(node[0], node[1] if node[0] == "num" else None, raw[off:off + size],
                                 {0: syms[off]} if off in syms else {}, scope, size, scope[3])
        if vals is None:
            raise ValueError(why)
        return vals[0]
    if node[0] == "arr":
        step = datac_size(node[2])[0]
        return "{ " + ", ".join(datac_text(node[2], raw, off + k * step, syms, scope) for k in range(node[1])) + " }"
    if node[0] == "union":
        why = None
        for k, (nm, sub) in enumerate(node[1]):
            n = datac_size(sub)[0]
            try:
                if any(raw[off + n:off + size]):
                    raise ValueError("a union with no member that holds all its bytes")
                text = datac_text(sub, raw, off, syms, scope)
            except ValueError as e:
                why = why or e
                continue
            return "{ " + (f".{nm} = " if k else "") + text + " }"
        raise ValueError(str(why))
    out, at = [], 0
    for o, sub in node[1]:
        if any(raw[off + at:off + o]):
            raise ValueError("a padding byte that is not zero")
        out.append(datac_text(sub, raw, off + o, syms, scope))
        at = o + datac_size(sub)[0]
    if any(raw[off + at:off + size]):
        raise ValueError("a padding byte that is not zero")
    if DATAC_SHORT and node[4] and len(out) > 1 and out[-1] == "0":  # canon locals: `{ x, y, z }`
        out.pop()
    return "{ " + ", ".join(out) + " }"


def datac_piece(name):
    """The directives of NAME's bytes in its subsegment's .s: ({byte offset: symbol} for `.word SYMBOL` lines, string
    count, the directives used)."""
    start, _, size, sub = _DATAC_PIECES[name]
    if sub not in _DATAC_LINES:
        s = os.path.join(ROOT, "asm", "data", sub)
        both = [s + x for x in (".rodata.s", ".data.s") if os.path.exists(s + x)]
        text = ""
        for x in both:
            with open(x, encoding="utf-8", errors="replace") as f:
                text += f.read()
        if text:
            _DATAC_LINES[sub] = [(int(a, 16), b, c) for a, b, c in re.findall(
                r"/\* ([0-9A-F]+) [0-9A-F]{8}(?: [0-9A-F]+)? \*/ \.(\w+) (\S+)", text)]
            _DATAC_LINES[sub].sort()
    syms, kinds, strings = {}, set(), 0
    import bisect
    rows = _DATAC_LINES[sub]
    for off, kind, arg in rows[bisect.bisect_left(rows, (start,)):bisect.bisect_left(rows, (start + size,))]:
        kinds.add(kind)
        far = re.fullmatch(r"D_([0-9A-F]{8})", arg)
        if kind == "word" and re.match(r"[A-Za-z_.]", arg) and not (
                far and not 0x80000000 < int(far.group(1), 16) < 0x80400000):
            syms[off - start] = arg
        strings += kind == "asciz"
    return syms, strings, kinds


def datac_at(va, sub):
    """The label at address VA in SUB's segment, or None."""
    seg = segment_of(sub)
    return next((k for k, p in _DATAC_PIECES.items() if p[1] == va and segment_of(p[3]) == seg), None)


def datac_values(kind, base, raw, syms, scope, elem, sub=""):
    """Element texts of RAW for one piece, or (None, reason)."""
    out = []
    for k in range(0, len(raw), elem):
        b = raw[k:k + elem]
        if kind == "ptr":
            s = syms.get(k)
            if s is None and b == b"\xff\xff\xff\xff":
                out.append("(void *) -1")
                continue
            if s is None and any(b):
                va = int.from_bytes(b, "big")
                s = datac_at(va, sub)
                if base == "char":  # its string, wherever the compiler put it
                    at = va - ovl001_base() if segment_of(sub) == "ovl001" else -1
                    rom = baserom()
                    end = rom.find(b"\0", at) if 0 < at < len(rom) else -1
                    if end > at and all(32 <= c < 127 or c in (9, 10) for c in rom[at:end]):
                        out.append(datac_string(rom[at:end]))
                        continue
                if s is None:
                    return None, f"raw address | 0x{int.from_bytes(b, 'big'):08X}"
            if s is None:
                out.append("NULL")
                continue
            if s.startswith(".") or s.startswith("jtbl_"):
                return None, "a code label | " + s
            if s in scope[0] or s in scope[1]:
                out.append(s)
            elif s in scope[2]:
                out.append("&" + s)
            else:
                return None, "not declared | " + s
        elif DATAC_BASIC[base][1] is None:
            t = datac_float(b)
            if t is None:
                return None, "NaN or infinity"
            out.append(t)
        else:
            v = int.from_bytes(b, "big", signed=DATAC_BASIC[base][1])
            out.append(str(v) if DATAC_BASIC[base][1] or v < 10 else f"0x{v:X}")
    return out, None


def datac_gfx(raw, syms, scope):
    """A display list's commands as gbi.h's static macros (libgfxd, F3DEX2), one a line, or (None, reason)."""
    import pygfxd as g
    bad = []

    def macro():
        g.gfxd_puts("    ")
        if g.gfxd_macro_id() == g.GfxdMacroId.Invalid:
            bad.append(g.gfxd_macro_offset())
        g.gfxd_macro_dflt()
        g.gfxd_puts(",\n")
        return 0
    for o in syms:
        if o % 8 != 4:
            return None, "an address in a Gfx's first word"
    names = {int.from_bytes(raw[o:o + 4], "big"): s for o, s in syms.items()}

    def label(addr, *_):
        if addr in names:
            g.gfxd_puts(names[addr] if names[addr] in scope[1] else "&" + names[addr])
            return 1
        return 0
    text, at = "", 0
    while at < len(raw):  # libgfxd stops at each end of list
        end = next((k + 8 for k in range(at, len(raw), 8) if raw[k] == 0xDF), len(raw))
        g.gfxd_input_buffer(bytes(raw[at:end]))
        room = bytes((end - at) * 60 + 4096)
        out = g.gfxd_output_buffer(room, len(room))
        g.gfxd_target(g.gfxd_f3dex2)
        g.gfxd_endian(g.GfxdEndian.big, 4)
        g.gfxd_macro_fn(macro)
        for cb in (g.gfxd_vtx_callback, g.gfxd_timg_callback, g.gfxd_dl_callback, g.gfxd_mtx_callback):
            cb(label)
        g.gfxd_execute()
        text += g.gfxd_buffer_to_string(out)
        at = end
    return (None, f"a command libgfxd does not know at +0x{bad[0]:X}") if bad else (text.rstrip("\n"), "")


def datac_define(name, decls, types, scope, last, align=4, tail=False):
    """NAME's piece as one C definition (a plain variable of its extern's type, the game's bytes as its value,
    exactly the piece's bytes long so the next one starts where the game has it), or (None, reason). LAST: nothing
    follows it in the segment. ALIGN: what the compiler aligns the next variable to."""
    off, va, size, seg = _DATAC_PIECES[name]
    raw = baserom()[off:off + size]
    syms, strings, dirs = datac_piece(name)
    if "header " + name in types:
        text = types["header " + name]
        return "" if text == "-" else f'#include "{text}"', f"header {size} bytes"
    if not decls and "header " + name not in types:
        return None, "no extern"
    kinds = {datac_kind(name, d, types) for p, d in decls}
    if len(kinds) != 1 or next(iter(kinds))[0] is None:
        return None, "; ".join(sorted({str(k[1]) for k in kinds}))
    kind, base, stars, dims, head = next(iter(kinds))
    if "init " + name in types:
        return f"{head} = {types['init ' + name]};", f"{kind} {base}{dims} {size} bytes by hand"
    if kind == "num" and syms:  # it would write an address as a number: the declaration's type is wrong
        return None, f"addresses in a table of {base}"
    node, scope = None, (*scope[:3], seg)
    if kind == "struct":
        try:
            node = ("opaque", "Gfx", 8, 8) if base == "Gfx" else datac_node(base + " x", types)
        except ValueError as e:
            return None, str(e)
    elem = 4 if kind == "ptr" else datac_size(node)[0] if node else DATAC_BASIC[base][0]
    sizes = [datac_const(x, types) for x in re.findall(r"\[([^\]]+)\]", dims)]
    if None in sizes:
        return None, "a size not read | " + dims
    want = elem
    for s in sizes:
        want *= s
    if va % (4 if dims or node else min(elem, 4)):  # gcc aligns an array to a word: the table starts before this label
        return None, "starts off its alignment"
    over, pad, edge = 0, "", (va + size) % 16 == 0 and not last
    if not dims or len(sizes) == dims.count("["):  # one value, or every size given
        room = want + 15 if last or edge else (want + 3) // 4 * 4  # zeros to the word, or to the object's end
        if want != size and not (want < size <= room and not any(raw[want:])):
            return None, f"{dims or 'one ' + base} is {want} bytes, the piece {size}"
        over = size - want
        raw = raw[:want]
    elif size % want:
        over = size % want
        if over > (15 if last or edge else 3) or any(raw[size - over:]):
            return None, f"{size} bytes is not whole {base}{dims}"
        raw = raw[:size - over]
    if over and not last:
        if over >= align and not edge:  # the next variable would come early
            return None, f"{over} zeros the next variable's alignment does not make"
        if over >= align:
            at = (va + size - over + 3) // 4 * 4
            pad = f"\n\nu8 D_{at:08X}_{segment_of(seg)}_pad[{va + size - at}] = {{ 0 }}; /* the next object starts at 16 bytes */"
    if tail:
        n = len(raw) // (want if len(sizes) < dims.count("[") else len(raw))
        return f"{head.replace('[]', f'[{n}]', 1)};{pad}", f"{kind} {base}{dims} {size} bytes, not initialised"
    if (dims or node) and not any(raw) and len(raw) > 3:
        n = len(raw) // (want if len(sizes) < dims.count("[") else len(raw))
        return f"{head.replace('[]', f'[{n}]', 1)} = {{ 0 }};{pad}", f"{kind} {base}{dims} {size} zero bytes"
    if base == "Gfx" and kind == "struct":
        rows, why = datac_gfx(raw, syms, scope)
        return (f"{head} = {{\n{rows}\n}};{pad}", f"Gfx {size} bytes") if rows else (None, why)
    if node or dims.count("[") > 2:
        try:
            if node is None:
                node = ("ptr",) if kind == "ptr" else ("num", base)
            for s in reversed(sizes if len(sizes) < dims.count("[") else sizes[1:]):
                node = ("arr", s, node)
            step = datac_size(node)[0]
            rows = [datac_text(node, raw, k, syms, scope) for k in range(0, len(raw), step)]
        except ValueError as e:
            return None, str(e)
        what = f"{kind} {base}{dims} {size} bytes"
        return (f"{head} = {{\n" + "".join(f"    {r},\n" for r in rows) + "};" if dims else f"{head} = {rows[0]};") + pad, what
    if strings and kind == "num" and elem == 1 and dims.count("[") == 1:
        body = raw.rstrip(b"\0")
        whole = len(body) + 1
        fit = dims == "[]" and whole <= size <= (whole + 3) // 4 * 4  # arrays are word-aligned (DATA_ALIGNMENT)
        head2 = head if fit or dims != "[]" else head.replace(f"{name}[]", f"{name}[{size}]")
        return f"{head2} = {datac_string(body)};", f"{kind} {base}{dims} {size} bytes"
    vals, why = datac_values(kind, base, raw, syms, scope, elem, seg)
    if vals is None:
        return None, why
    if not dims:
        return f"{head} = {vals[0]};{pad}", f"{kind} {base} {size} bytes"
    per = sizes[-1] if dims.count("[") > 1 else \
        (1 if kind == "ptr" else {1: 16, 2: 12, 4: 6 if DATAC_BASIC[base][1] is None else 8, 8: 4}[elem])
    rows = [vals[k:k + per] for k in range(0, len(vals), per)]
    if dims.count("[") > 1:
        body = "\n".join("    { " + ", ".join(r) + " }," for r in rows)
    else:
        body = "\n".join("    " + ", ".join(r) + "," for r in rows)
    return f"{head} = {{\n{body}\n}};{pad}", f"{kind} {base}{dims} {size} bytes"


def datac_file(cname, texts, types, decl_index, head_scope, region, cuts, inside, onward=False):
    """FILE's INCLUDE_RODATA pieces as C: the run of them that ends where REGION ((start, end) of
    the file's rodata in the ROM) does, each ending where the next starts, as plain variables; (new text, [(name,
    "C" or "asm", what)], the run's ROM offset or None)."""
    cpath = os.path.join(ROOT, "src", cname)
    text = texts[cpath]
    pieces = _DATAC_PIECES
    own = datac_scope(text)  # what is in scope: the headers and the file itself
    own = (own[0], own[1] | {nm for nm in own[2] if decl_index.get(nm) and
                             re.search(r"\b" + nm + r"\s*\[", decl_index[nm][0][1])}, own[2])
    scope = tuple(a | b for a, b in zip(head_scope, own))
    lines, report, depth, found = text.split("\n"), [], 0, []
    for i, ln in enumerate(lines):
        if re.match(r"\s*#\s*if", ln):
            depth += 1
        elif re.match(r"\s*#\s*endif", ln):
            depth -= 1
        m = re.match(r"INCLUDE_RODATA\(\s*\"([^\"]*)\"\s*,\s*(\w+)\s*\);\s*$", ln)
        if not m:
            continue
        found.append((i, depth, *m.groups()))
    at, stop, align, waiting, tail = region[1], False, 4, [], onward
    for i, depth, folder, name in reversed(found):
        if stop:
            report.append((name, "asm", "before a piece left as assembly"))
            continue
        path, defs, back = os.path.join(ROOT, folder, name + ".s"), [], at
        labels = [name]
        if folder != "data":  # datac's own lines, one for each label of a `data` subsegment
            with open(path, encoding="utf-8", errors="replace") as f:
                labels = re.findall(r"^dlabel (\w+)", f.read(), re.M) or [name]
        labels = [y for x in labels for y in [x] + cuts.get(x, []) if y not in inside]
        if not labels:  # all of it is inside an object that starts before it
            waiting.append((i, name))
            continue
        for lab in reversed(labels):  # a piece's .s may hold more labels than the one it is named by
            why = "inside #if" if depth else "a jump table" if lab.startswith("jtbl_") else \
                "no layout" if lab not in pieces else \
                "does not end where the next starts" if pieces[lab][0] + pieces[lab][2] != back else None
            defn = None
            if why is None:
                off, va, size, _ = pieces[lab]
                tail = tail and va % 4 == 0 and not any(baserom()[off:off + size])
                defn, why = datac_define(lab, decl_index.get(lab, []), types, scope,
                                         back == region[1] and not region[2], 4 if tail else align, tail)
                if defn:  # one u8 or s16 by itself is aligned to its size, anything else to a word
                    m = re.match(r"(?:const |volatile )*(\w+) \w+ = ", defn)
                    align = min(4, DATAC_BASIC.get(m.group(1), (4,))[0]) if m else 4
            if defn is None:
                report.append((lab, "asm", why))
                if onward:  # none of the file will be written: say what stops each of the others too
                    back, align = pieces.get(lab, (back,))[0], 4
                    continue
                stop = True
                break
            defs.insert(0, defn)
            back = pieces[lab][0]
            report.append((lab, "C", why))
        if stop and not defs:
            report += [(n, "asm", "inside an object not written") for _, n in waiting]
            continue
        lines[i] = (lines[i] + "\n\n" if stop else "") + "\n\n".join(filter(None, defs))  # the .s may keep its first labels
        lines[i] = lines[i] or None
        for k, n in waiting:
            lines[k] = None
            report.append((n, "C", "inside " + inside[n]))
        waiting, at = [], back
    text = re.sub(r"\n\n\0", "", "\n".join("\0" if x is None else x for x in lines)).replace("\0", "")
    return text, report, at if at != region[1] else None


def locals_mode(target, dry):
    """canon locals FILE|all [dry]: INCLUDE_RODATA pieces that only initialise locals, written there."""
    global _DATAC_PIECES, DATAC_SHORT
    DATAC_SHORT = True
    texts = {}
    for d, ext in (("include", ".h"), ("src", C_EXT)):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if n.endswith(ext):
                with open(os.path.join(ROOT, d, n), encoding="utf-8", errors="replace") as f:
                    texts[os.path.join(ROOT, d, n)] = f.read()
    types = datac_types(texts)
    names = set(rodata_pieces())
    decls = datac_decls(names, texts)
    _DATAC_PIECES, _, _ = datac_layout("", decls, types)
    scope = datac_scope("\n".join(t for p, t in texts.items() if p.endswith(".h")))
    asm = ""  # what a function still in assembly loads keeps its label
    for func in re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', "\n".join(t for p, t in texts.items() if p.endswith(C_EXT)), re.M):
        with open(sfile_of(func), encoding="utf-8", errors="replace") as f:
            asm += f.read()
    new, done, left = dict(texts), 0, []
    for p, text in sorted(texts.items()):
        if not p.endswith(C_EXT) or (target != "all" and os.path.basename(p) != os.path.basename(target)):
            continue
        for name in re.findall(r'^INCLUDE_RODATA\("[^"]+", (\w+)\);', text, re.M):
            word = re.compile(r"\b" + name + r"\b")
            if word.search(asm):
                left.append(f"{os.path.basename(p)} {name}: a function still in assembly loads it")
                continue
            code = {q: re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)
                    for q, t in new.items() if word.search(t)}
            uses = [(q, m.start()) for q, t in code.items() for m in word.finditer(t)
                    if not re.search(r'INCLUDE_RODATA\("[^"]+", $|^[ \t]*extern [^;]*$', t[:m.start()][-400:].rsplit("\n", 1)[-1])]
            take = re.compile(r"^([ \t]+(?:const )?(\w+) \w+) = " + name + r";([^\n]*)$", re.M)
            here = list(take.finditer(code.get(p, "")))
            if not uses or len(here) != len(uses):
                if any(re.search(r"\b\w+ = " + name + ";", code[q]) for q in code):
                    left.append(f"{os.path.basename(p)} {name}: {len(uses) - len(here)} of {len(uses)} uses are not a declaration")
                continue
            live = [d for q, d in decls.get(name, [])]
            text_def, what = datac_define(name, [(p, d) for d in live], types, scope, True)
            if text_def is None or {m.group(2) for m in here} != {what.split()[1].split("[")[0]} or "[" in what.split()[1]:
                left.append(f"{os.path.basename(p)} {name}: {what}")
                continue
            init = re.sub(r"\s+", " ", text_def.split(" = ", 1)[1].split(";\n")[0].rstrip(";"))
            tail = re.search(r"^extern [^;]*\b" + name + r";[ \t]*(/\*[^\n]*?\*/)?[ \t]*$", "\n".join(new[q] for q in code), re.M)
            note = " " + tail.group(1) if tail and tail.group(1) else ""

            def put(m):
                line = m.group(1) + " = " + init + ";" + (m.group(3).rstrip() or note)
                if len(line) <= 118:
                    return line
                pad, rows, row = re.match(r"\s*", m.group(1)).group(0) + "    ", [], ""
                for part in re.split(r"(?<=,) (?=\{)" if "{ {" in init else r"(?<=,) ", init[2:-2]):
                    if row and len(pad + row + part) > 112:
                        rows.append(pad + row.rstrip())
                        row = ""
                    row += part + " "
                return m.group(1) + " = {" + (m.group(3).rstrip() or note) + "\n" + "\n".join(rows + [pad + row.rstrip()]) + \
                    "\n" + pad[:-4] + "};"
            t = new[p]
            for m in reversed(here):  # the offsets are the text's own: comments were blanked, not cut
                k = take.match(t, m.start())
                t = t[:m.start()] + put(k or m) + t[(k or m).end():]
            t = re.sub(r'^INCLUDE_RODATA\("[^"]+", ' + name + r"\);\n\n?", "", t, flags=re.M)
            new[p] = t
            for q in code:
                new[q] = re.sub(r"^[ \t]*extern [^;{}]*\b" + name + r";[^\n]*\n", "", new[q], flags=re.M)
            done += 1
            if dry:
                print(f"{os.path.basename(p)} {name}: {put(here[0]).strip()[:150]}")
    if not dry:
        for p, t in new.items():
            if t != texts[p]:
                with open(p, "w", encoding="utf-8", newline="\n") as f:
                    f.write(t)
    for ln in left:
        print("left:", ln)
    named = [f"{os.path.basename(q)}: {n}" for q, t in new.items() for n in names if t != texts[q] and
             re.search(r"\b" + n + r"\b", t) and not re.search(r"\b" + n + r"\b", re.sub(r"/\*.*?\*/", "", t, flags=re.S))]
    print(f"canon locals: {done} pieces are local initialisers{' (dry)' if dry else ''}, {len(left)} left; "
          f"comments that still name one: {', '.join(named) or 'none'}")
    return 0


def datac_split():
    """asm/ made again from re2.us.yaml (splat, then fixasm), after datac changed its `.data` lines."""
    global _RODATA_PIECES, _TEXT_SPANS, _RODATA_SIZES
    shutil.rmtree(os.path.join(ROOT, "asm"), ignore_errors=True)
    rc, out, err = run([sys.executable, "-m", "splat", "split", "re2.us.yaml"], cwd=ROOT)
    if rc:
        sys.exit("canon datac: splat: " + (err or out)[-1500:])
    rc, out, err = run([sys.executable, os.path.abspath(__file__), "fixasm"], cwd=ROOT)
    if rc:
        sys.exit("canon datac: fixasm: " + (err or out)[-1500:])
    _RODATA_PIECES = _TEXT_SPANS = _RODATA_SIZES = None


def datac(target, dry=False, given=None, keep=False):
    """canon datac FILE|all [dry] [keep] [types=GIVEN]."""
    import contextlib
    import io
    texts = {}
    for h in sorted(os.listdir(os.path.join(ROOT, "include"))):
        if h.endswith(".h"):
            p = os.path.join(ROOT, "include", h)
            with open(p, encoding="utf-8", errors="replace") as f:
                texts[p] = f.read()
    cfiles = sorted(n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith(C_EXT)) if target == "all" \
        else [os.path.basename(target)]
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(C_EXT):
            with open(os.path.join(ROOT, "src", n), encoding="utf-8", errors="replace") as f:
                texts[os.path.join(ROOT, "src", n)] = f.read()
    global _DATAC_PIECES
    types = datac_types(texts)
    original = dict(texts)
    before = dict(rodata_pieces())
    done = {}  # .c path: the ROM offset its .data starts at
    counts = {}
    decl_index = datac_decls(set(rodata_pieces()), texts)
    hand = ""
    if given:  # for what nothing declares: a declaration in the tree wins, but for a `merge`
        with open(given, encoding="utf-8") as f:
            hand = "".join(line.split("#")[0].rstrip() + "\n" for line in f)
        own = {w for d in re.findall(r"^extern\b[^;]*;", hand, re.M)
               for w in re.findall(r"\w+", d) if w in rodata_pieces() or re.fullmatch(r"D_[0-9A-F]{8}_\w+", w)}
        for k, v in datac_decls(own, {given: hand}).items():
            if re.search(r"^merge " + k + r"\b", hand, re.M):
                decl_index[k] = v
            decl_index.setdefault(k, v)
    for nm, n, al in re.findall(r"^sizeof (\w+) (\w+) ?(\w*)$", hand, re.M):
        types["sizeof " + nm] = (int(n, 0), int(al or "4", 0))
    for nm, body in re.findall(r"^init (\w+) (.*)$", hand, re.M):
        types["init " + nm] = body.replace("\\n", "\n")
    for nm, body in re.findall(r"^layout (\w+) \{(.*)\}$", hand, re.M):
        types["struct " + nm] = body
    _DATAC_PIECES, cuts, inside = datac_layout(hand, decl_index, types)
    head_scope = datac_scope("\n".join(t for p, t in texts.items() if p.endswith(".h")))
    with open(os.path.join(ROOT, "re2.us.yaml"), newline="") as f:
        yaml = f.read()
    starts = sorted({int(x, 16) for x in re.findall(r"^\s*(?:start:\s*|- \[)0x([0-9A-Fa-f]+)", yaml, re.M)})
    inc = {(nm, int(o, 16)) for o, nm in re.findall(r"- \[0x([0-9A-F]+), \.data, (\w+)\]", yaml)}
    regions = {}  # file: (its rodata's start, end, whether its own .data follows, from an earlier run)
    for o, nm in re.findall(r"- \[0x([0-9A-F]+), \.rodata, (\w+)\]", yaml):
        e = next((s for s in starts if s > int(o, 16)), int(o, 16))
        regions[nm] = (int(o, 16), e, (nm, e) in inc)
    with open(os.path.join(ROOT, "re2.ld")) as f:  # a file's .data beside its .rodata, nothing between
        objs = re.findall(r"build/src/(\w+)\.o\((\.\w+)\);", f.read())
    beside = {a for (a, s), (b, t) in zip(objs, objs[1:]) if a == b and {s, t} == {".data", ".rodata"}}
    whole = {nm: (int(o, 16), next((s for s in starts if s > int(o, 16)), int(o, 16)), False)
             for o, nm in re.findall(r"- \[0x([0-9A-F]+), data, (\w+)\]", yaml)}
    for n in cfiles:
        cpath = os.path.join(ROOT, "src", n)
        stem = stem_of(n)
        if stem in whole:
            mine = sorted((p[0], x) for x, p in _DATAC_PIECES.items() if whole[stem][0] <= p[0] < whole[stem][1] and p[3] == stem)
            lines = "".join(f'\nINCLUDE_RODATA("data", {x});\n' for _, x in mine if not any(x in c for c in cuts.values()))
            own = texts[cpath].replace("INCLUDE_RODATA(", "INCLUDE_KEPT(")
            new, report, run_at = datac_file(n, {**texts, cpath: own.rstrip("\n") + "\n" + lines}, types, decl_index,
                                             head_scope, whole[stem], cuts, inside, True)
            part = any(where == "asm" for _, where, _ in report)
            for name, where, what in report:
                key = ("asm", "in a file datac could write only in part") if part and where == "C" else \
                    (where, re.sub(r"\d+", "N", what.split(" | ")[0]))
                counts[key] = counts.get(key, 0) + 1
                if dry:
                    print(f"{n} {name} {where} {what}")
            if not part:
                new = new.rstrip("\n").replace("INCLUDE_KEPT(", "INCLUDE_RODATA(") + "\n"
                if re.search(r"^top " + stem + r"$", hand, re.M):
                    body = texts[cpath].rstrip("\n")
                    if not new.startswith(body):
                        sys.exit(f"canon datac: top {stem}: its text changed")
                    k = re.match(r"(?:#include [^\n]*\n)+", body).end()
                    new = body[:k] + "\n" + new[len(body):].strip("\n") + "\n" + body[k:] + "\n"
                texts[cpath] = new
                done[cpath] = whole[stem][0]
            continue
        if "INCLUDE_RODATA" not in texts[cpath]:
            continue
        if stem not in beside or stem not in regions:
            k = ("asm", "its .data is not linked beside its .rodata" if stem in regions else "no .rodata")
            counts[k] = counts.get(k, 0) + texts[cpath].count("\nINCLUDE_RODATA(")
            continue
        new, report, run_at = datac_file(n, texts, types, decl_index, head_scope, regions[stem], cuts, inside)
        for name, where, what in report:
            key = (where, re.sub(r"\d+", "N", what.split(" | ")[0]))
            counts[key] = counts.get(key, 0) + 1
            if dry:
                print(f"{n} {name} {where} {what}")
        if new == texts[cpath]:
            continue
        texts[cpath] = new
        done[cpath] = run_at
    moved = sum(c for (w, _), c in counts.items() if w == "C")
    print(f"canon datac: {moved} pieces in C in {len(done)} files; left as assembly:")
    for (w, what), c in sorted(counts.items(), key=lambda kv: -kv[1]):
        if w == "asm":
            print(f"canon datac:   {c:5} {what}")
    if dry or not done:
        return 0

    def write(p, t):
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(t)

    def revert(cpath):
        texts[cpath] = original[cpath]
        write(cpath, texts[cpath])
        del done[cpath]

    def split():
        """re2.us.yaml with a `.data` line for each file of DONE, and asm/ made again from it."""
        y = yaml
        for cpath, a in done.items():
            stem = stem_of(cpath)
            if stem in whole:
                y = y.replace(f"- [0x{a:X}, data, {stem}]", f"- [0x{a:X}, .data, {stem}]")
                continue
            y = re.sub(r"^ *- \[0x[0-9A-F]+, \.data, " + stem + r"\]\n", "", y, flags=re.M)
            line = f"      - [0x{a:X}, .data, {stem}]\n"
            keep = r"\g<0>" if a != regions[stem][0] else ""  # no .rodata left before it
            y, k = re.subn(r"^ *- \[0x[0-9A-F]+, \.rodata, " + stem + r"\]\n", lambda m: m.expand(keep) + line, y, flags=re.M)
            if k != 1:
                sys.exit(f"canon datac: {stem} has {k} .rodata lines in re2.us.yaml")
            seg = [m for m in re.finditer(r"^  - name: \w+\n((?:    .*\n)*?)    subsegments:\n", y, re.M)
                   if m.end() <= y.index(line)][-1:]
            seg = seg[0] if seg else None
            if seg and "subalign:" not in seg.group(1):
                rom0, va0 = (int(re.search(rf"^    {w}: (0x[0-9A-Fa-f]+)", seg.group(1), re.M).group(1), 16)
                             for w in ("start", "vram"))
                if (va0 + a - rom0) % 16 == 0:  # the game's .data starts at 16, whatever .rodata's length
                    y = y[:seg.end(1)] + "    subalign: 16\n" + y[seg.end(1):]
        write(os.path.join(ROOT, "re2.us.yaml"), y)
        datac_split()
        lost = []  # a label only the converted tables pointed at: splat makes no piece for it now
        for cpath in done:
            stem = stem_of(cpath)
            for folder, name in re.findall(r"^INCLUDE_RODATA\(\s*\"([^\"]*)\"\s*,\s*(\w+)\s*\);", texts[cpath], re.M):
                if name in before and not os.path.exists(os.path.join(ROOT, folder, name + ".s")):
                    lost.append(f"{name} = 0x{before[name][1]:X}; // segment:{stem}\n")
        named = "\n".join(re.sub(r"/\*.*?\*/|//[^\n]*", "", x, flags=re.S) for p, x in texts.items() if p.endswith(C_EXT))
        for x in [x for p, x in texts.items() if p.endswith(C_EXT)]:  # what is still in assembly names
            for d, n in re.findall(r"^\s*INCLUDE_(?:ASM|RODATA)\(\s*\"([^\"]*)\"\s*,\s*(\w+)", x, re.M):
                if os.path.exists(os.path.join(ROOT, d, n + ".s")):
                    with open(os.path.join(ROOT, d, n + ".s"), encoding="utf-8", errors="replace") as f:
                        named += "\n" + " ".join(re.findall(r"(?:%(?:hi|lo)\(|\.word )([A-Za-z_]\w*)", f.read()))
        named = set(re.findall(r"\w+", named))
        up = os.path.join(ROOT, "undefined_syms.txt")
        with open(up) as f:
            have = f.read()
        add = [f"{x} = 0x{before[x][1]:X}; /* {o} + 0x{before[x][0] - _DATAC_PIECES[o][0]:X} */\n"
               for x, o in sorted(inside.items()) if x in named and x in before and before[x][3] in {stem_of(c) for c in done} and not re.search(rf"^{x} =", have, re.M)]
        if add:
            write(up, have.rstrip("\n") + "\n" + "".join(add))
            print(f"canon datac: {len(add)} labels inside a merged object that the code still names, now in undefined_syms.txt")
        if lost:
            p = os.path.join(ROOT, "symbol_addrs.txt")
            with open(p) as f:
                t = f.read()
            write(p, t.rstrip("\n") + "\n" + "".join(x for x in lost if x not in t))
            print(f"canon datac: {len(lost)} labels only converted tables pointed at, now in symbol_addrs.txt")
            datac_split()

    for p, t in texts.items():
        if t != original[p]:
            write(p, t)
    want = baserom()
    split()

    def differing():
        """The files whose bytes differ, segment by segment (the build's map gives where each segment landed):
        every differing file when the segment kept its length, else the one at its first difference (the
        files after it only moved)."""
        with open(os.path.join(ROOT, "build", "code.bin"), "rb") as f:
            got = f.read()
        with open(os.path.join(ROOT, "build", "re2.map")) as f:
            mp = f.read()
        with open(os.path.join(ROOT, "re2.us.yaml")) as f:
            y = f.read()
        rows = yaml_rows(y)
        spans = [(int(o, 16), int(nx[0], 16), nm) for (o, k, nm), nx in zip(rows, rows[1:]) if nm]
        segs = re.findall(r"- name: (\S+)\n\s+type: code\n\s+start: 0x([0-9A-F]+)", y)
        segs = [(n, int(s, 16)) for n, s in segs] + [("end", len(want))]
        bad = set()
        for (n, s), (_, e) in zip(segs, segs[1:]):
            a = re.search(r"0x([0-9a-f]+)\s+" + n + r"_ROM_START = ", mp)
            b = re.search(r"0x([0-9a-f]+)\s+" + n + r"_ROM_END = ", mp)
            if not (a and b):
                continue
            g, w = got[int(a.group(1), 16):int(b.group(1), 16)], want[s:e]
            if g == w:
                continue
            if len(g) == len(w):
                bad |= {nm for x, z, nm in spans if s <= x < e and g[x - s:z - s] != w[x - s:z - s]}
            else:
                d = next((i for i in range(min(len(g), len(w))) if g[i] != w[i]), min(len(g), len(w)))
                bad |= {nm for x, z, nm in spans if x <= s + d < z}
        return bad
    for rnd in range(1, 40):
        log = io.StringIO()
        with contextlib.redirect_stdout(log):
            rc = build(4)
        if rc == 0:
            print(f"canon datac: build MATCHES after round {rnd}; {len(done)} files keep their pieces in C")
            return 0
        if keep:
            print(f"canon datac: round {rnd} differs, left as it is:\n" + log.getvalue()[-3000:])
            return 1
        bad = set(re.findall(r"^(\w+): (?:cc1|as):", log.getvalue(), re.M))
        if not bad and "link: " in log.getvalue():  # a name no object defines: the file that should
            for sym in set(re.findall(r"undefined reference to `(\w+)'", log.getvalue())):
                bad |= {rodata_pieces()[sym][3]} if sym in rodata_pieces() else set()
        if not bad and "link: " not in log.getvalue():
            bad = differing()
        back = [c for c in done if stem_of(c) in bad]
        if not back:
            print("canon datac: the build differs in files datac did not touch:\n" + log.getvalue()[-3000:])
            return 1
        for c in back:
            revert(c)
        print(f"canon datac: round {rnd}: put back {', '.join(sorted(os.path.basename(c) for c in back))}")
        why = [ln for ln in log.getvalue().splitlines() if ln.startswith(("canon build:   ", "  ", "link: "))
               or ": cc1:" in ln]
        print("\n".join("canon datac:     " + ln.strip() for ln in why[:15]))
        split()
    return 1


def address_only():
    """[(name, address)] of what the last build's objects use and none defines: the linker is told an address
    (undefined_syms*.txt). None before the first build. A name undefined_syms.txt gives and nothing uses is listed too,
    as `(only asm)`: its line can go. MODE `address` prints them with their files."""
    elf = os.path.join(ROOT, "build", "re2.elf")
    if not os.path.exists(elf):
        return None
    given = {}
    for n in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt", "renamed_syms.ld", "undefined_syms.txt"):
        with open(os.path.join(ROOT, n)) as f:
            given.update((k, 1) for k in re.findall(r"^(\w+) *= *\w+;", f.read(), re.M))
    _, o, _ = run([NM, elf])
    return sorted(((nm, int(a, 16) & 0xFFFFFFFF) for a, nm in re.findall(r"^([0-9a-f]+) A (\w+)$", o, re.M)
                   if nm in given), key=lambda x: x[1])


def address_report():
    """Every name of address_only() with the files whose objects use it."""
    users = {}
    top = os.path.join(ROOT, "build", "src")
    objs = [os.path.join("build", "src", n) for n in os.listdir(top) if n.endswith(".o")]
    for i in range(0, len(objs), 60):
        _, o, _ = run([NM, "-A", "-u", *objs[i:i + 60]], cwd=ROOT)
        for f, nm in re.findall(r"([\w.]+)\.o:\s+U (\w+)$", o, re.M):
            users.setdefault(nm, []).append(f)
    rows = address_only() or []
    for nm, a in rows:
        print(f"{a:08X} {nm:<34} {','.join(users.get(nm, ['(only asm)']))[:200]}")
    print(f"canon address: {len(rows)} names are only an address")


def bytes_need_notes():
    """{src file: how many comments say a form is there because the bytes need it, with no FAKE mark}."""
    import collections
    say = re.compile(r"\bbytes (?:all )?need\b|\bneeded (?:for|by) the bytes\b|\bfor the bytes\b|\b(?:needed )?to match\b", re.I)
    out = collections.Counter()
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(C_EXT):
            with open(os.path.join(ROOT, "src", n), encoding="utf-8") as f:
                for c in re.findall(r"/\*.*?\*/|//[^\n]*", f.read(), re.S):
                    if "FAKE" not in c and say.search(" ".join(c.split())):
                        out[n] += 1
    return out


def nameless_asset_keys(folder):
    """{key: uses} of the extracted JSON files' keys that name nothing: unkNN, unknown, fieldNN."""
    import collections
    out = collections.Counter()
    for n in os.listdir(folder):
        if n.endswith(".json"):
            with open(os.path.join(folder, n), encoding="utf-8") as f:
                out.update(re.findall(r'"((?:unk|unknown|field)_?[0-9A-Fa-f]*)":', f.read()))
    return out


def extern_files():
    """{variable: the files that declare it extern} over src/ and include/."""
    out = {}
    for d in ("src", "include"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if n.endswith((".c", ".cpp", ".h")):
                with open(os.path.join(ROOT, d, n), encoding="utf-8") as f:
                    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", f.read(), flags=re.S)
                for m in re.finditer(r"^extern\s+[^;(]*?\b(\w+)\s*(?:\[[^;]*\])?\s*;|^extern\s+[^;(]*\(\s*\*\s*(\w+)[^;]*;",
                                     text, re.M):
                    out.setdefault(m[1] or m[2], set()).add(n)
    return out


def done_report():
    """Is it done: each criterion measured on its own, never one percentage alone."""
    if not os.path.isdir(os.path.join(ROOT, "asm")):
        sys.exit("canon done: no asm/ here; run `canon.py rom` first")
    funcs, places, stale = {}, {}, 0
    for d, p in sorted(all_function_files(), key=lambda x: -os.path.getmtime(x[1])):  # the newest split first
        info = function_info(p)
        if info and info[2] in places:
            stale += 1
        elif info:
            places[info[2]] = info[0]
            funcs[info[0]] = info[1]
    if stale:
        print(f"canon done: asm/ holds {stale} files of an earlier split, not counted (delete asm/ and split again)")
    src = ""
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(C_EXT):
            with open(os.path.join(ROOT, "src", n)) as f:
                src += f.read() + "\n"
    heads = ""
    for n in sorted(os.listdir(os.path.join(ROOT, "include"))):
        if n.endswith(".h"):
            with open(os.path.join(ROOT, "include", n)) as f:
                heads += f.read() + "\n"
    asm = set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)', src))
    # hand-written source .s (no C compiles to it; kept as source, as sm64 and OoT keep theirs):
    # each glabel..endlabel is a function, 4 bytes an instruction line
    hand, hand_text = {}, ""
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(".s"):
            with open(os.path.join(ROOT, "src", n)) as f:
                text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
            hand_text += text
            for m in re.finditer(r"^glabel (\w+)\n(.*?)^endlabel \1$", text, re.M | re.S):
                hand[m.group(1)] = 4 * sum(1 for ln in m.group(2).splitlines()
                                           if re.match(r"\s+[a-z]", ln))
            if "#include" in text:  # a library's own .s (ultralib: LEAF/END): its object's global
                obj = os.path.join(ROOT, "build", "src", stem_of(n) + ".o")  # text symbols, each to
                rc, o, err = run([os.path.join(BIN, "mips64-elf-nm.exe"), "-n", "--defined-only", obj])
                syms = [(int(ln.split()[0], 16), ln.split()[2]) for ln in o.splitlines()  # the next
                        if len(ln.split()) == 3 and ln.split()[1] == "T"]
                rc, o, err = run([os.path.join(BIN, "mips64-elf-size.exe"), "-A", obj])
                end = next((int(ln.split()[1]) for ln in o.splitlines() if ln.startswith(".text ")), 0)
                for k, (a, s) in enumerate(syms):  # or the section's end
                    hand[s] = (syms[k + 1][0] if k + 1 < len(syms) else end) - a
    funcs.update(hand)
    for n in sorted(os.listdir(os.path.join(ROOT, "asm"))):  # an `asm` subsegment: in no C file
        info = n.endswith(".s") and function_info(os.path.join(ROOT, "asm", n))
        if info:
            funcs[info[0]] = info[1]
            asm.add(info[0])
    in_c = {f: s for f, s in funcs.items() if f not in asm}
    total_b, c_b = sum(funcs.values()), sum(in_c.values())
    # names: a function or data name still made of its address
    placeholder_fn = [f for f in in_c if re.match(r"^func_[0-9A-F]{8}", f)]
    placeholder_d = set(re.findall(r"\bD_[0-9A-F]{8}\w*", src + heads + hand_text))
    unk_fields = len(re.findall(r"\bunk[0-9A-Fa-f]+\b", src + heads))
    bare = sub_code_comments(src + heads, lambda s: s, lambda s: " " * len(s.split("\n")[0]) +
                             "\n" * s.count("\n"))  # comments out (a note's "reloads unkC;" is no member)
    # a member's line: a declaration, several names on it included, or a nested block's closing `} unkNN;`
    unk_members = sum(len(re.findall(r"\bunk[0-9A-Fa-f]+\b", m.group(0))) for m in re.finditer(
        r"^[ \t]+(?:\}|(?!return\b)[A-Za-z_]\w*[\s*]+[\w(*])(?:(?!->|\.|=)[^;{}\n])*;", bare, re.M))
    m2c_locals = {(k, w) for k, text in enumerate(re.split(r"^\}", re.sub(r"/\*.*?\*/|//[^\n]*", "", src, flags=re.S),
                                                           flags=re.M))
                  for w in re.findall(r"\b(?:temp_\w+|var_\w+|phi_\w+|sp[0-9A-F]{2,3})\b", text)}
    stems = [n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith((".c", ".cpp", ".s"))]
    at_stems = [n for n in stems if re.search(r"(?:^|_)80[0-9A-F]{6}", n)]
    pins = len(re.findall(r"\bregister\b[^;\n]*\basm\s*\(", src))
    inline = len(re.findall(r"\b(?:__asm__|asm)\b\s*(?:volatile\s*)?\(", src)) - pins
    types = set(re.findall(r"^\}\s*(\w+);", src + heads, re.M)) | \
        set(re.findall(r"^typedef [^;({\n]*[ *](\w+);", src + heads, re.M))
    placeholder_t = sorted(t for t in types if not re.fullmatch(r"v?[suf]\d+", t) and
                           t not in ("MtxF34", "Fixed16") and
                           re.search(r"Unk|^Ovl\d{3}|^D_[0-9A-F]{8}|[a-z][0-9A-F]{2,}$", t))
    arg_params = len(re.findall(r"\barg\d+\b", re.sub(r"/\*.*?\*/|//[^\n]*", "", src + heads, flags=re.S)))
    fakes = len(re.findall(r"\bM2C_\w+", src))
    packed = len(re.findall(r"\*\s*\(\s*[us]\d+\s*\*\s*\)\s*&", src))
    routine = len(re.findall(r"\*\s*\(\s*[us]\d+\s*\*\s*\)\s*&[\w.\[\]>()* -]*?(?:->|\.)Routine_[0-3]\b", src))
    packed -= routine
    fake_marks = sum(fake_mark_keys().values())
    kept, stale = fake_kept(fake_mark_keys())
    # one prototype per function: declared once, in a module header
    decl, defs, multi, local, twice, after = proto_scan()
    differ = proto_differ(decl, defs)
    print("canon done - every criterion measured (not one percentage):")
    print(f"  1 code in C        {len(in_c):>5} of {len(funcs)} functions; {c_b:,} of {total_b:,} bytes "
          f"({100 * c_b / max(total_b, 1):.2f}%)")
    if hand:
        print(f"    of which {len(hand)} hand-written source .s functions, {sum(hand.values()):,} bytes "
              f"(no C compiles to them; kept as source like sm64/OoT)")
    ro_all, ro_asm, pieces, dat, bins = done_data(src)
    print(f"  1 data in C        {ro_all - ro_asm:,} of {ro_all + dat:,} bytes in C "
          f"({100 * (ro_all - ro_asm) / max(ro_all + dat, 1):.2f}%); still assembly: {pieces} INCLUDE_RODATA pieces, "
          f"{ro_asm:,} bytes, and {dat:,} bytes in `data` subsegments; {len(bins)} named binary pieces (RSP microcode) "
          f"({', '.join(f'{n} {b:,}' for n, b in bins)})")
    bare = address_only()
    if bare is not None:
        ram = [n for n, a in bare if a < 0xA0000000]
        print(f"    variables with no definition: {len(ram)} names in RAM are only an address for the linker"
              + (f" ({', '.join(ram[:8])}{', ..' if len(ram) > 8 else ''})" if ram else "")
              + f"; {len(bare) - len(ram)} hardware registers")
    print(f"  2 real names      {len(placeholder_fn)} of {len(in_c)} functions in C still func_ADDR; "
          f"{len(placeholder_d)} D_ADDR data names; {unk_members} unkXX members declared ({unk_fields} uses); "
          f"{len(placeholder_t)} placeholder type names; {arg_params} uses of an argN name; "
          f"{len(m2c_locals)} m2c local names (temp_, var_, spXX); "
          f"{len(at_stems)} of {len(stems)} source files named by address")
    if os.path.exists(os.path.join(ROOT, "include", "flags.h")):
        named, bare, left = bits_write([], True)
        open_bits = sum(not k.endswith("no section") for k in left)
        print(f"    flags              {named} of {named + bare} uses of include/flags.h's words named; {open_bits} bits "
              f"neither named nor said to be unknown (canon bits count)")
    print(f"    assembly inside C  {inline} __asm__ statements, {pins} register pins")
    print(f"  3 no FAKE          {fakes} m2c macros; {fake_marks} FAKE marks, "
          f"{kept} kept as cited kinds (fake_kept.txt), {fake_marks - kept} left")
    print(f"    {routine} uses of Routine_0..3 as one word or by halves (four bytes, the game's own access)")
    print(f"    {packed} more loads and stores of one word or half over packed members (the game's own access)")
    needs = bytes_need_notes()
    print(f"    {sum(needs.values())} more forms in {len(needs)} files kept for the bytes, said in a comment"
          + (f" (most: {', '.join(f'{n} {k}' for n, k in needs.most_common(4))})" if needs else ""))
    for s in stale:
        print(f"    fake_kept.txt {s}")
    man = os.path.join(ROOT, "build", "assets_re2", "asset_manifest.tsv")
    if os.path.exists(man):
        with open(man) as f:
            rows = [ln.split("\t") for ln in f if not ln.startswith("#") and ln.strip()]
        real = sum(1 for r in rows if not r[1].endswith(".bin"))
        print(f"  4 assets           {real} of {len(rows)} files in a real format; {len(rows) - real} raw .bin")
        keys = nameless_asset_keys(os.path.dirname(man))
        print(f"    {sum(keys.values())} nameless keys in the JSON files"
              + (f" ({', '.join(f'{k} {n}' for k, n in keys.most_common(6))})" if keys else ""))
    else:
        print("  4 assets           not measured (run re2_rom.py extract build/assets_re2)")
    print(f"  5 one prototype    {len(multi)} functions declared in more than one file"
          + (": " + ", ".join(f"{k} ({' '.join(sorted({p for p, _, _ in decl[k]}))})" for k in sorted(multi))
             if 0 < len(multi) <= 10 else "")
          + f"; {len(local)} copied into a .c that does not define them"
          + (": " + ", ".join(sorted(local)) if 0 < len(local) <= 10 else "")
          + f"; {len(twice)} twice in one file; {len(after)} below their definition; "
          + f"{sum(1 for f in differ if not f[0])} differ from their definition, "
          + f"{sum(1 for f in differ if f[0])} more only write a typed pointer as void *")
    var = {n: ps for n, ps in extern_files().items() if len(ps) > 1}
    print(f"    {len(var)} variables declared in more than one file"
          + (": " + ", ".join(f"{n} ({' '.join(sorted(ps))})" for n, ps in sorted(var.items())) if 0 < len(var) <= 10 else ""))
    print(f"  6 fresh-clone build not measured here (needs a clean clone + baserom)")
    return 0


def c_blocks(text):
    """{function name: its C block} from a C file: each function written in C, with the lines
    between the item before it (an INCLUDE_ASM/INCLUDE_RODATA line or another function) and it."""
    lines = text.split("\n")
    blocks, pending, i = {}, [], 0
    while i < len(lines):
        ln = lines[i]
        if ln.startswith(("INCLUDE_ASM(", "INCLUDE_RODATA(", "#include")):
            pending = []
            i += 1
            continue
        m = re.match(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*$", ln)
        if m and m.group(1) not in ("if", "while", "for", "switch", "return", "sizeof"):
            # a definition (any name: renamed functions too): to its closing brace at column 0
            body = [ln]
            while i + 1 < len(lines) and not lines[i].startswith("}"):
                i += 1
                body.append(lines[i])
            blocks[m.group(1)] = "\n".join(pending + body)
            pending = []
            i += 1
            continue
        pending.append(ln)
        i += 1
    return blocks


def rename():
    """The `old new` pairs of renames.txt (a file you make in the root), applied to src/, include/, undefined_syms.txt and
    symbol_addrs_ida.txt (whole words, string and character literals left alone). ultra_names.h's
    bridge `#define new old` lines become `#define new new` and are dropped. It rewrites text only: the
    fresh split (the asm files take the new names), fixasm and the build are the steps after it, by hand.
    Rerun it after merging a branch that still uses old names; it changes nothing twice."""
    pairs = {}
    if not os.path.isfile(os.path.join(ROOT, "renames.txt")):
        sys.exit("canon rename: no renames.txt in the repository root (lines `old new`)")
    with open(os.path.join(ROOT, "renames.txt")) as f:
        for ln in f:
            w = ln.split("#")[0].split()
            if len(w) == 2:
                pairs[w[0]] = w[1]
    if not pairs:
        return 0
    for k in pairs:  # a name renamed again: straight to its last one
        seen = {k}
        while pairs[k] in pairs and pairs[k] not in seen:
            seen.add(pairs[k])
            pairs[k] = pairs[pairs[k]]
    pat =re.compile(r"\b(" + "|".join(re.escape(k) for k in pairs) + r")\b")
    paths = [os.path.join(ROOT, "src", n) for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith((".c", ".cpp", ".s"))]
    paths += [os.path.join(ROOT, "include", n) for n in os.listdir(os.path.join(ROOT, "include")) if n.endswith(".h")]
    paths.append(os.path.join(ROOT, "undefined_syms.txt"))
    paths.append(os.path.join(ROOT, "symbol_addrs_ida.txt"))
    paths.append(os.path.join(ROOT, "symbol_addrs.txt"))
    paths.append(os.path.join(ROOT, "canon-decompilation-tools", "fake_kept.txt"))
    # a renamed function neither symbol file holds: splat would name it by address again
    known = set()
    for n in ("symbol_addrs_ida.txt", "symbol_addrs.txt", "undefined_syms.txt"):
        with open(os.path.join(ROOT, n)) as f:
            known.update(m.group(1) for m in re.finditer(r"^(\w+)\s*=", pat.sub(lambda m: pairs[m.group(1)], f.read()), re.M))
    with open(os.path.join(ROOT, "symbol_addrs_ida.txt")) as f:
        segments = set(re.findall(r"segment:(\w+)", f.read()))
    with open(os.path.join(ROOT, "re2.us.yaml")) as f:  # one with no function is in no IDA line
        segments |= set(re.findall(r"^  - name: (\w+)", f.read(), re.M))
    inside = set()  # splat's own names for an address inside a table (another overlay reads it there)
    p = os.path.join(ROOT, "undefined_syms_auto.txt")
    if os.path.exists(p):
        with open(p) as f:
            inside = set(re.findall(r"^(D_[0-9A-F]{8}_\w+) = ", f.read(), re.M))
    texts = []
    for q in paths[:-4]:
        with open(q, encoding="utf-8") as f:
            texts.append(pat.sub(lambda m: pairs[m.group(1)], f.read()))

    def used(name):
        return any(re.search(rf"\b{name}\b", x) for x in texts)

    def in_c(name):  # defined at the file's level: not extern, no parenthesis before the name
        return any(re.search(rf"^(?!extern\b|typedef\b|#)\w[\w \t*]*\b{name}\b[^()\n;]*(?:;|=|\{{)", x, re.M) for x in texts)

    adds, linked = [], []
    for old, new in pairs.items():
        m = re.fullmatch(r"func_([0-9A-F]{8})_(\w+)", old)
        if m and m.group(2) in segments and new not in known:  # a host-named inline helper has no address
            adds.append(f"{new} = 0x{m.group(1)}; // type:func segment:{m.group(2)}\n")
        m = re.fullmatch(r"D_([0-9A-F]{8})_(\w+)", old)
        if m and m.group(2) in segments and new not in known:  # data: the same, with no type
            if old in inside and (in_c(new) or not used(new)):
                pass  # its variable is in C, or nothing names the address any more
            elif old in inside:  # declared to splat it would cut the table in two, and no file includes the cut-off part
                linked.append(f"{new} = 0x{m.group(1)}; /* inside a table of {m.group(2)}'s */\n")
            else:
                adds.append(f"{new} = 0x{m.group(1)}; // segment:{m.group(2)}\n")
            known.add(new)
    for old, new in pairs.items():  # an address in no segment (bss, another overlay's RAM): splat's D_ADDR
        m = re.fullmatch(r"D_([0-9A-F]{8})", old)
        if m and new not in known:
            adds.append(f"{new} = 0x{m.group(1)};\n")
            known.add(new)
    if linked:
        p = os.path.join(ROOT, "undefined_syms.txt")
        with open(p) as f:
            text = f.read()
        with open(p, "w", newline="\n") as f:
            f.write(text.rstrip("\n") + "\n" + "".join(linked))
        print(f"canon rename: {len(linked)} names for addresses inside a table added to undefined_syms.txt")
    if adds:
        head = "// functions and data that symbol_addrs_ida.txt does not hold\n"
        p = os.path.join(ROOT, "symbol_addrs.txt")
        with open(p) as f:
            text = f.read()
        with open(p, "w", newline="\n") as f:
            f.write(text + ("" if head in text else head) + "".join(adds))
        print(f"canon rename: {len(adds)} names (functions and data) added to symbol_addrs.txt")
    files = words = 0
    # a comment first (renamed: it names the types), then a string or character literal (left alone)
    lits = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
    for p in paths:
        with open(p) as f:
            text = f.read()
        parts, k, at = [], 0, 0
        for lit in lits.finditer(text):
            if lit.group(0)[0] in "\"'":
                part, c = pat.subn(lambda m: pairs[m.group(1)], text[at:lit.start()])
                parts += [part, lit.group(0)]
                k, at = k + c, lit.end()
        part, c = pat.subn(lambda m: pairs[m.group(1)], text[at:])
        new, k = "".join(parts) + part, k + c
        new = re.sub(r"^#define (\w+)\s+\1[ \t]*(?:/\*.*?\*/)?[ \t]*\n", "", new, flags=re.M)  # bridges now X X
        if new != text:
            with open(p, "w", newline="\n") as f:
                f.write(new)
            files, words = files + 1, words + k
    print(f"canon rename: {len(pairs)} names; {words} uses rewritten in {files} files")
    return 0


C_KEYWORDS = set("auto break case char const continue default do double else enum extern float for goto if "
                 "inline int long register return short signed sizeof static struct switch typedef union "
                 "unsigned void volatile while asm".split())


def unfake(cfile, spec):
    """A FAKE mark's plain form measured: CFILE checked with the 1-based lines of SPEC (`12`,
    `12,40`, `12-14`) deleted in memory, the function that holds the first of them compiled and compared."""
    with open(cfile, encoding="utf-8", errors="replace") as f:
        lines = f.read().split("\n")
    drop = set()
    for part in spec.split(","):
        a, _, b = part.partition("-")
        drop.update(range(int(a), int(b or a) + 1))
    head = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\(")
    func = None
    for i in range(min(drop) - 1, -1, -1):  # the nearest definition head above: not a statement, not a prototype
        m = head.match(lines[i])
        if m and not lines[i].startswith(("if", "while", "for", "switch", "return", "else")) \
                and not lines[i].rstrip().endswith(";"):
            func = m.group(1)
            break
    if func is None:
        print(f"canon unfake: no function head above {cfile}:{min(drop)}")
        return 2
    csrc = with_prelude("\n".join(ln for i, ln in enumerate(lines, 1) if i not in drop))
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    work = tempfile.mkdtemp(prefix="canon_unfake_", dir=os.path.join(ROOT, "build"))
    try:
        status, detail, _ = check_source(func, csrc, sfile_of(func), work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    print(f"canon unfake: {func} without {os.path.basename(cfile)}:{spec}: {status} {detail}".rstrip())
    return 0


def treenames(spec, out):
    """Names for every table under a pointer table: see the usage line."""
    body = re.compile(r"^(?!extern|typedef|#|/|\*)[A-Za-z_][\w \*]*?\b(\w+)((?:\[[^\]\n]*\])*) = (?:\{(.*?)\}|(&?\w+));",
                      re.M | re.S)
    tables = {}
    for p in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if p.endswith(C_EXT):
            with open(os.path.join(ROOT, "src", p), encoding="utf-8") as f:
                for m in body.finditer(f.read()):
                    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", m.group(3) if m.group(3) is not None else m.group(4), flags=re.S)
                    tables[m.group(1)] = [w.strip().lstrip("&") for w in text.replace("{", "").replace("}", "").split(",") if w.strip()]
    pairs, paths, order = {}, {}, []

    def walk(name, levels, at):
        """every D_ name under NAME with its path of (level, index)"""
        if not levels or name not in tables:
            return
        for i, kid in enumerate(tables[name]):
            if re.match(r"[A-Za-z_]", kid) and kid != "NULL":
                if kid.startswith("D_"):
                    if kid not in paths:
                        order.append(kid)
                    paths.setdefault(kid, []).append(at + [(levels[0], i)])
                walk(kid, levels[1:], at + [(levels[0], i)])

    def label(path):
        d = dict(path)
        who = {0: "Leon", 1: "Claire"}[d["player"]] if "player" in d else ""
        if "room" in d:
            return f"{who}Room{d['stage'] + 1}{d['room']:02X}"
        if "stage" in d:
            return f"{who}Stage{d['stage'] + 1}"
        if "stage0" in d:
            return f"{who}Stage{d['stage0']}"
        rest = "".join({"em": "Em%02x", "em10": "Em%02x", "pl": "Pl%02x", "w": "W%02x", "n": "%d"}[k] % (i + 16 * (k == "em10"))
                       for k, i in path if k != "player")
        return who + rest

    with open(spec, encoding="utf-8") as f:
        lines = [ln.split("#")[0].split() for ln in f]
    for w in lines:
        if len(w) < 2:
            continue
        w[1], _, child = w[1].partition("=")
        child = child or w[1] + "_*"
        pairs[w[0]] = w[1]
        if len(w) == 2:
            continue
        if w[0] not in tables:
            print(f"canon treenames: {w[0]}: no table of that name in src/")
            return 2
        paths.clear()
        order.clear()
        walk(w[0], w[2:], [])
        for kid in order:
            ps = paths[kid]
            path = ps[0]
            if len({dict(p).get("player") for p in ps}) > 1:
                path = [x for x in path if x[0] != "player"]
            lab = label(path)
            if lab:
                pairs.setdefault(kid, child.replace("*", lab))
    twice = [n for n, c in __import__("collections").Counter(pairs.values()).items() if c > 1]
    if twice:
        print(f"canon treenames: {len(twice)} names given to more than one table: {', '.join(twice[:8])}")
        return 1
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.writelines(f"{a} {b}\n" for a, b in pairs.items())
    print(f"canon treenames: {len(pairs)} pairs in {out}")
    return 0


def namecheck(tsvs, hold):
    """Naming maps checked before renames.txt takes them: see the usage line."""
    deff = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{}]*\)\s*(?:[^;{}()]+;\s*)*\{", re.M)
    inc = re.compile(r'INCLUDE_ASM\("asm/nonmatchings/\w+", (\w+)\);')
    word = re.compile(r"[A-Za-z_]\w*")
    home, words = {}, set()
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if n.endswith(C_EXT):
            with open(os.path.join(ROOT, "src", n), encoding="utf-8", errors="replace") as f:
                text = f.read()
            for m in list(deff.finditer(text)) + list(inc.finditer(text)):
                home.setdefault(m.group(1), stem_of(n))
            for m in re.finditer(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;\n]*$", text, re.M):  # a head, no `;`
                if not m.group(0).startswith(("if", "while", "for", "switch", "return", "else")):
                    home.setdefault(m.group(1), stem_of(n))
            words.update(word.findall(text))
    for p in [os.path.join(ROOT, "include", n) for n in os.listdir(os.path.join(ROOT, "include")) if n.endswith(".h")] \
            + [os.path.join(ROOT, n) for n in ("undefined_syms.txt", "symbol_addrs_ida.txt", "renames.txt")]:
        if os.path.exists(p):
            with open(p, encoding="utf-8", errors="replace") as f:
                words.update(word.findall(f.read()))
    done = dict(rename_pairs())
    renamed = set(done)
    seen_f, seen_n, clean, held, faults, applied = {}, {}, [], [], 0, 0
    for t in tsvs:
        with open(t, encoding="utf-8") as f:
            for i, ln in enumerate(f, 1):
                if ln.strip().lower().startswith("# skipped"):
                    break  # the file's skipped section: function<tab>reason, no names
                if not ln.strip() or ln.startswith("#"):
                    continue
                w = ln.rstrip("\n").split("\t")
                where = f"{os.path.basename(t)}:{i}"
                if len(w) < 2 or not w[0].startswith("func_"):
                    continue  # a header row or a skipped line
                fn, name = w[0].strip(), w[1].strip()
                if done.get(fn) == name:
                    applied += 1
                    continue
                bad = []
                if fn not in home:
                    bad.append("function not in src")
                if fn in renamed:
                    bad.append("function already renamed in renames.txt")
                if not re.fullmatch(r"[A-Za-z_]\w*", name) or name in C_KEYWORDS:
                    bad.append("not a C identifier")
                if len(name) > 40:
                    bad.append(f"{len(name)} characters")
                if name in words:
                    bad.append("name already a word in the tree")
                if name.startswith("func_") or re.search(r"_[0-9A-F]{8}", name):
                    bad.append("name looks like an address name")
                if fn in seen_f:
                    bad.append(f"function also named at {seen_f[fn]}")
                if name in seen_n:
                    bad.append(f"name also given at {seen_n[name]}")
                seen_f.setdefault(fn, where)
                seen_n.setdefault(name, where)
                if bad:
                    faults += 1
                    print(f"  {where}: {fn} -> {name}: " + "; ".join(bad))
                elif home[fn] in hold:
                    held.append(f"{fn} {name}\t# {home[fn]}")
                else:
                    clean.append(f"{fn} {name}")
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    for fname, rows in (("namecheck_pairs.txt", clean), ("namecheck_held.txt", held)):
        with open(os.path.join(ROOT, "build", fname), "w", newline="\n") as f:
            f.write("".join(r + "\n" for r in rows))
    print(f"canon namecheck: {len(clean)} clean, {len(held)} held, {faults} faults, {applied} already applied "
          f"(build/namecheck_pairs.txt, build/namecheck_held.txt)")
    return 1 if faults else 0


def hasmclean(path):
    """A hasm file's .s as splat wrote it (hasm_in_src_path), made source in place: each line's
    `/* ROM VRAM WORD */` goes (its indentation stays, so delay slots still read one space in),
    as do the `nonmatching` size lines, spimdisasm's banner and its handwritten notes."""
    with open(path) as f:
        lines = f.read().splitlines()
    out = []
    for ln in lines:
        if re.match(r"\s*nonmatching \w+", ln) or "Generated by spimdisasm" in ln \
                or ln.strip() == "/* Handwritten function */":
            continue
        ln = re.sub(r"/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/  ", "", ln)
        ln = ln.replace(" /* handwritten instruction */", "")
        if out and not out[-1].strip() and not ln.strip():
            continue  # one blank line where several were
        out.append(ln.rstrip())
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(out).strip("\n") + "\n")
    print(f"canon hasmclean: {path}: {len(lines)} lines -> {len(out)}")
    return 0


def rodatamove(piece):
    """After a rodata resplit: INCLUDE_RODATA lines whose .s is gone from their folder. Migrated
    into a function's .s (splat moves a constant one function uses): dropped. Now in another file's
    folder: moved to that file's .c, after its last line, in address order."""
    inc = re.compile(r'^INCLUDE_RODATA\("asm/nonmatchings/(\w+)", (\w+)\);\n?', re.M)
    srcs = [stem_of(n) for n in sorted(os.listdir(os.path.join(ROOT, "src")))
            if n.endswith(C_EXT) and (stem_of(n) == piece or n.startswith(piece + "_"))]
    adds, dropped, moved, changed = {}, 0, 0, set()
    for s in srcs:
        path = c_file(s)
        with open(path) as f:
            text = f.read()
        keep = text
        for m in inc.finditer(text):
            folder, name = m.group(1), m.group(2)
            if os.path.exists(os.path.join(ROOT, "asm", "nonmatchings", folder, name + ".s")):
                continue
            keep = keep.replace(m.group(0), "", 1)
            owner = next((d for d in srcs if os.path.exists(os.path.join(ROOT, "asm", "nonmatchings", d,
                                                                         name + ".s"))), None)
            if owner:
                adds.setdefault(owner, []).append(name)
                moved += 1
            else:
                dropped += 1
        if keep != text:
            changed.add(s)
            with open(path, "w", newline="\n") as f:
                f.write(re.sub(r"\n{3,}", "\n\n", keep))
    # rodata .s files no INCLUDE_RODATA covers yet (a resplit made them): only in the files this run
    # changed; elsewhere a C function may emit those bytes itself (cosf's P[0])
    for s in sorted(changed | set(adds)):
        folder = os.path.join(ROOT, "asm", "nonmatchings", s)
        if not os.path.isdir(folder):
            continue
        with open(c_file(s)) as f:
            text = f.read()
        for n in sorted(os.listdir(folder)):
            nm = stem_of(n)
            if n.endswith(".s") and not is_func_file(os.path.join(folder, n)) and f", {nm});" not in text \
                    and nm not in adds.get(s, []):
                adds.setdefault(s, []).append(nm)
                moved += 1

    def addr(n, folder=None):
        m = re.search(r"_([0-9A-F]{8})", n)
        if m:
            return int(m.group(1), 16)
        try:  # a named symbol (jpeg_std_message_table): the address in its .s
            with open(os.path.join(ROOT, "asm", "nonmatchings", folder or "", n + ".s")) as f:
                m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", f.read())
            return int(m.group(1), 16) if m else 0
        except OSError:
            return 0

    def first_rodata(fn_s):  # the lowest rodata address a function's .s carries (migrated)
        try:
            with open(fn_s) as f:
                a = [int(x, 16) for x in re.findall(r"^dlabel \w+?_([0-9A-F]{8})", f.read(), re.M)]
        except OSError:
            return None
        return min(a) if a else None
    for owner, names in adds.items():
        path = c_file(owner)
        with open(path) as f:
            text = f.read()
        for n in sorted(names, key=addr):
            line = f'INCLUDE_RODATA("asm/nonmatchings/{owner}", {n});\n\n'
            at = None  # before the first INCLUDE_ASM whose function's rodata is above this one
            for m in re.finditer(r'^INCLUDE_ASM\("asm/nonmatchings/\w+", (\w+)\);', text, re.M):
                r = first_rodata(os.path.join(ROOT, "asm", "nonmatchings", owner, m.group(1) + ".s"))
                if r is not None and r > addr(n):
                    at = m.start()
                    break
            for m in inc.finditer(text):  # or the first INCLUDE_RODATA above it, if that is earlier
                if addr(m.group(2), m.group(1)) > addr(n, owner):
                    at = m.start() if at is None else min(at, m.start())
                    break
            text = text[:at] + line + text[at:] if at is not None else text.rstrip("\n") + "\n\n" + line
        with open(path, "w", newline="\n") as f:
            f.write(text.rstrip("\n") + "\n")
    # a line left above a function whose .s carries lower rodata (a table before it migrated into a
    # later function): down past the last such function, and past a parked function's #endif
    down = 0
    asm_line = re.compile(r'^INCLUDE_ASM\("asm/nonmatchings/\w+", (\w+)\);(\s*#endif\b.*)?', re.M)
    for s in srcs:
        path = c_file(s)
        with open(path) as f:
            text = f.read()
        before = text
        for m in sorted(inc.finditer(before), key=lambda m: -addr(m.group(2), m.group(1))):
            past = None
            for a in asm_line.finditer(text):
                r = first_rodata(os.path.join(ROOT, "asm", "nonmatchings", s, a.group(1) + ".s"))
                if r is not None and r < addr(m.group(2), m.group(1)):
                    past = a
            line = m.group(0).rstrip("\n")
            if past is None or past.end() < text.index(line):
                continue
            text = text[:past.end()] + "\n\n" + line + text[past.end():]
            text = text.replace(line + "\n", "", 1)
            down += 1
        if text != before:
            with open(path, "w", newline="\n") as f:
                f.write(re.sub(r"\n{3,}", "\n\n", text))
    print(f"canon rodatamove: {piece}: {dropped} migrated into functions (dropped), {moved} lines placed "
          f"in {len(adds)} files, {down} moved down past a function's rodata")


def movefiles(piece, old):
    with open(old) as f:
        text = f.read()
    blocks = c_blocks(text)
    includes = [ln for ln in text.split("\n") if ln.startswith("#include")]
    moved = 0
    for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not (n == piece + ".c" or n.startswith(piece + "_")):
            continue
        p = os.path.join(ROOT, "src", n)
        with open(p) as f:
            new = f.read()
        here = 0
        for fn, block in blocks.items():
            pat = re.compile(r'INCLUDE_ASM\("[^"]+", ' + fn + r'\);')
            if pat.search(new):
                new = pat.sub(lambda _: block.strip("\n"), new, count=1)
                here += 1
        if not here:  # only a file a function moved into gets OLD's includes (KMC files must not)
            continue
        moved += here
        for inc in includes:
            if inc not in new:
                new = inc + "\n" + new if not new.startswith("#include") else new.replace(
                    new.split("\n")[0], new.split("\n")[0] + "\n" + inc, 1)
        with open(p, "w", newline="\n") as f:
            f.write(new)
    print(f"canon movefiles: {moved} of {len(blocks)} C functions moved into {piece}'s files")
    return 0 if moved == len(blocks) else 1


def filenames(mapfile, dry):
    """Source files renamed by MAPFILE's `OLD NEW` lines (stems; `x.h y.h` for a header)."""
    with open(mapfile, encoding="utf-8") as f:
        pairs = [tuple(ln.split("#")[0].split()[:2]) for ln in f if ln.split("#")[0].strip()]
    here = {}
    for d in ("src", "include"):
        for n in os.listdir(os.path.join(ROOT, d)):
            stem, ext = os.path.splitext(n)
            if ext in (".c", ".cpp", ".s", ".h"):
                here[n if ext == ".h" else stem] = f"{d}/{n}"
    bad = [f"no file {o}" for o, _ in pairs if o not in here]
    bad += [f"not a name: {n}" for _, n in pairs if not re.fullmatch(r"[a-z]\w*(\.h)?", n)]
    old = {o for o, _ in pairs}
    final = [n for n in here if n not in old] + [n for _, n in pairs]
    seen = {}
    for n in final:  # Windows folds case, and a .c and a .s of one stem make one .o
        if n.lower() in seen:
            bad.append(f"two files called {n}")
        seen[n.lower()] = n
    if len(old) != len(pairs):
        bad.append("a file renamed twice")
    if bad:
        sys.exit("canon filenames: " + "; ".join(bad))
    stems = {o: n for o, n in pairs if not o.endswith(".h")}
    heads = {o: n for o, n in pairs if o.endswith(".h")}
    plain = {o for o in stems if o in set(segments().values())}  # `ovl011` alone is still the segment
    alt = lambda names: "|".join(sorted(map(re.escape, names), key=len, reverse=True))
    rules = []
    if set(stems) - plain:
        rules.append((re.compile(r"(?<![\w:])(" + alt(set(stems) - plain) + r")\b(?!\.h)"), stems))
    if plain:
        rules.append((re.compile(r"(?<!\w)(" + alt(plain) + r")(?=\.[cs]\b)"), stems))
        rules.append((re.compile(r"(?<=matchings/)(" + alt(plain) + r")(?=[\"/])"), stems))
    if heads:
        rules.append((re.compile(r"(?<!\w)(" + alt(heads) + r")(?!\w)"), heads))
    files = [os.path.join(ROOT, p) for p in here.values()]
    files += [os.path.join(ROOT, n) for n in ("undefined_syms.txt", "symbol_addrs.txt", "renames.txt", "README.md",
                                              "canon-decompilation-tools/fake_kept.txt")]
    uses = touched = 0

    def rewrite(path, sub):
        nonlocal uses, touched
        with open(path, encoding="utf-8", newline="") as f:
            text = f.read()
        new, k = sub(text)
        uses += k
        if k:
            touched += 1
            if not dry:
                with open(path, "w", encoding="utf-8", newline="") as f:
                    f.write(new)

    def by_rules(text):
        n = 0
        for rx, names in rules:
            text, k = rx.subn(lambda m: names[m.group(1)], text)
            n += k
        return text, n

    def in_yaml(text):
        text, k = re.subn(r"(- \[0x[0-9A-Fa-f]+, [.\w]+, )(\w+)(?=[\],])",
                          lambda m: m.group(1) + stems.get(m.group(2), m.group(2)), text)
        return text, k

    def in_toolchains(text):
        return re.subn(r"^(\w+)( +)(?=\S)", lambda m: (stems[m.group(1)] + " " * max(1, len(m.group(1) + m.group(2)) -
                       len(stems[m.group(1)]))) if m.group(1) in stems else m.group(0), text, flags=re.M)

    for p in files:
        if os.path.exists(p):
            rewrite(p, by_rules)
    rewrite(os.path.join(ROOT, "re2.us.yaml"), in_yaml)
    rewrite(os.path.join(ROOT, "toolchains.txt"), in_toolchains)
    rewrite(os.path.join(ROOT, "toolchains.txt"), by_rules)
    if not dry:
        for o, n in pairs:
            src = here[o]
            dst = os.path.dirname(src) + "/" + (n if o.endswith(".h") else n + os.path.splitext(src)[1])
            rc, out, err = run(["git", "-C", ROOT, "mv", src, dst])
            if rc:
                sys.exit(f"canon filenames: git mv {src} {dst}: {err.strip()}")
    print(f"canon filenames: {len(pairs)} files{' (dry)' if dry else ' renamed'}; "
          f"{touched} files name them; now delete asm/, split, fixasm, build")
    return 0


RTL_INSN = re.compile(r"^\((insn|jump_insn|call_insn)(?::\w+)? (\d+) ")
RTL_NOTE_LINE = re.compile(r'^\(note \d+ \d+ \d+ \(?"[^"]*"\)? (\d+)\)')


def rtl_insns(path, func):
    """[(uid, text, source line)] of one function in a cc1 RTL dump, in dump order."""
    out, cur, line, inside = [], None, None, False
    with open(path, errors="replace") as f:
        for ln in f:
            if ln.startswith(";; Function "):
                inside = ln.split()[2] == func
                continue
            if not inside:
                continue
            m = RTL_NOTE_LINE.match(ln)
            if m:
                line = int(m.group(1))
                continue
            m = RTL_INSN.match(ln)
            if m:
                cur = [int(m.group(2)), ln.strip(), line]
                out.append(cur)
            elif cur is not None and ln.strip() and not ln.startswith(("(note", ";;", "(barrier", "(code_label")):
                cur[1] += " " + ln.strip()
            else:
                cur = None
    return out


def rtl_dest(text):
    """(destination register number, its mode text) of an insn's set, or None."""
    m = re.search(r"\(set \(reg(?:/\w)*:(\w+) (\d+)", text)
    return (int(m.group(2)), m.group(1)) if m else None


def rtl_short(text):
    """An insn's set, shortened for one line."""
    m = re.search(r"\(set (.*)", text)
    s = m.group(1) if m else text
    s = re.sub(r"\s+", " ", re.sub(r"\((expr_list|insn_list):.*$", "", s))
    return s[:110]


def trace(func, cfile):
    """The register/scheduling wall, measured: our cc1n64 decisions beside the game's code."""
    sfile = sfile_of(func)
    info = function_info(sfile)
    with open(cfile) as f:
        csrc = f.read()
    if "common.h" not in csrc:
        csrc = PRELUDE + csrc
    for old in glob.glob(os.path.join(ROOT, "build", f"canon_trace_{func}_*")):
        if time.time() - os.path.getmtime(old) > 120:  # not one another trace is writing now
            shutil.rmtree(old, ignore_errors=True)
    work = tempfile.mkdtemp(prefix=f"canon_trace_{func}_", dir=os.path.join(ROOT, "build"))
    c = os.path.join(work, "t.c")
    with open(c, "w", newline="\n") as f:
        f.write(csrc)
    extra = ["-I", os.environ["RE2_INCLUDE"]] if os.environ.get("RE2_INCLUDE") else []
    tc = toolchain_for(os.path.splitext(os.path.basename(cfile))[0])
    if not tc.get("cxx"):
        tc = TOOLCHAINS["sn64"]
    run([CPP, *extra, *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
         "-D__GNUC__=2", "-DNON_MATCHING", c,
         os.path.join(work, "t.i")])  # NON_MATCHING: a parked function's C, as check compiles it
    if tc.get("cxx"):  # the wrapper cc1() puts round a C++ file
        with open(os.path.join(work, "t.i")) as f:
            pre = f.read()
        with open(os.path.join(work, "t.i"), "w", newline="\n") as f:
            f.write('extern "C" {\n' + pre + '\n}\n')
    rc, o, err = run([tc["cc1"], *tc["cflags"], "-g", "-dr", "-ds", "-dL", "-df", "-dc", "-dS", "-dl", "-dg", "-dR", "-dd",
                      os.path.join(work, "t.i"), "-o", os.path.join(work, "t.s")], cwd=work)
    if rc:
        sys.exit("canon trace: cc1: " + err[:500])
    if tc.get("cxx"):  # cc1plus heads a function's dump with its whole prototype
        for dump in glob.glob(os.path.join(work, "t.i.*")):
            with open(dump, errors="replace") as f:
                txt = f.read()
            with open(dump, "w", newline="\n") as f:
                f.write(re.sub(r"^;; Function [^\n(]*?([\w:~]+) ?\([^\n]*$", r";; Function \1", txt, flags=re.M))
    lreg = {u: (t, ln) for u, t, ln in rtl_insns(os.path.join(work, "t.i.lreg"), func)}
    final = rtl_insns(os.path.join(work, "t.i.sched2"), func)
    # dbr fills delay slots after sched2: (insn N (sequence[ (jump_insn B ...) (insn F ...) ]))
    slots = {}
    with open(os.path.join(work, "t.i.dbr"), errors="replace") as f:
        dtxt = f.read().split(f";; Function {func}\n", 1)[-1].split(";; Function ", 1)[0]
    for seq in re.split(r"\n\(insn(?::\w+)? \d+ \d+ \d+ \(sequence\[", dtxt)[1:]:
        inner = [int(m.group(1)) for m in re.finditer(r"\n\s+\((?:insn|jump_insn|call_insn)(?::\w+)? (\d+) ",
                                                         seq.split("\n(", 1)[0])]
        if len(inner) > 1:
            slots[inner[0]] = inner[1:]
    if slots:
        filler = {u for fs in slots.values() for u in fs}
        byuid = {r[0]: r for r in final}
        reordered = []
        for r in final:
            if r[0] in filler:
                continue
            reordered.append(r)
            reordered += [byuid[u] for u in slots.get(r[0], []) if u in byuid]
        final = reordered
    # the pseudos: uses, live length, calls crossed, deaths, local or global allocation, home
    pseudo = {}
    with open(os.path.join(work, "t.i.lreg"), errors="replace") as f:
        txt = f.read().split(f";; Function {func}", 1)[-1].split(";; Function ", 1)[0]
    for m in re.finditer(r"Register (\d+) used (\d+) times across (\d+) insns([^.]*)", txt):
        q = pseudo[int(m.group(1))] = {"uses": int(m.group(2)), "live": int(m.group(3))}
        rest = m.group(4)
        c = re.search(r"crosses (\d+) call", rest)
        q["calls"] = int(c.group(1)) if c else 0
        dd = re.search(r"dies in (\d+) place", rest)
        q["dies"] = int(dd.group(1)) if dd else None
        q["block"] = "local" if " in block " in rest else "global"
    with open(os.path.join(work, "t.i.greg"), errors="replace") as f:
        gtxt = f.read().split(f";; Function {func}", 1)[-1].split(";; Function ", 1)[0]
    for m in re.finditer(r"(\d+) in (\d+)", gtxt.split(";; Hard regs used")[0].split(";; Register dispositions")[-1]):
        pseudo.setdefault(int(m.group(1)), {})["hard"] = int(m.group(2))
    for m in re.finditer(r";; Register (\d+) in (\d+)\.", txt):
        pseudo.setdefault(int(m.group(1)), {})["hard"] = int(m.group(2))
    galloc = re.search(r";; \d+ regs to allocate:([\d ]+)", gtxt)
    gorder = [int(x) for x in galloc.group(1).split()] if galloc else []
    conflicts = {int(m.group(1)): m.group(2).split() for m in re.finditer(r";; (\d+) conflicts:([\d ]+)", gtxt)}
    prefs = {int(m.group(1)): m.group(2).split() for m in re.finditer(r";; (\d+) preferences:([\d ]+)", gtxt)}
    for n, q in pseudo.items():  # global.c's allocno priority: floor_log2(refs) * refs / live * 10000
        u, lv = q.get("uses"), q.get("live")
        if u and lv:
            q["prio"] = int((u.bit_length() - 1) * u * 10000 / lv)
    # the game's instructions
    game = []
    with open(sfile) as f:
        inside = False
        for line in f:
            if line.startswith("glabel "):
                inside = True
            elif line.startswith("endlabel "):
                break
            m = INS.match(line) if inside else None
            if m:
                game.append((m.group(2), m.group(3)))
    names = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3"] + [f"t{i}" for i in range(8)] + \
            [f"s{i}" for i in range(8)] + ["t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
    print(f"canon trace: {func} - {len(game)} game instructions, {len(final)} insns after the final schedule")
    print("  final insn order (uid): line | ours | pseudo before allocation | the game's instruction at that place")
    gi, prev_jump = 0, False
    for uid, text, line in final:
        if "blockage" in text or re.search(r"^\(insn(?::\w+)? \d+ \d+ \d+ \((use|clobber) ", text):
            continue  # emits no instruction
        if prev_jump and gi < len(game) and game[gi][0] == "nop":
            print(f"  {'':>4} {'':<5} {'':<5} {'(delay slot: the assembler`s nop)':<34} | {'nop':<46} |")
            gi += 1
        prev_jump = text.startswith(("(call_insn", "(jump_insn"))
        d = rtl_dest(text)
        before = lreg.get(uid)
        pd = rtl_dest(before[0]) if before else None
        ours = f"{names[d[0]]}" if d and d[0] < 32 else (f"r{d[0]}" if d else "-")
        p = f"pseudo {pd[0]}" if pd and pd[0] >= 64 else ""
        if pd and pd[0] in pseudo:
            q = pseudo[pd[0]]
            p += f" (uses {q.get('uses', '?')}, live {q.get('live', '?')})"
        g = f"{game[gi][0]} {game[gi][1]}" if gi < len(game) else ""
        gi += 1
        # an integer divide is one insn but several instructions (div, the zero and overflow
        # checks, mflo/mfhi): those game rows belong to this row. A multiply's mflo/mfhi
        # is an insn of its own (a move from lo/hi), so it keeps its own row.
        if re.search(r"\{\w*(div|mod)\w*?(si|di)\d", text):
            while gi < len(game) and game[gi - 1][0] not in ("mflo", "mfhi") and \
                    game[gi][0] in ("mflo", "mfhi", "bnez", "bne", "nop", "break", "addiu", "lui"):
                g += f" + {game[gi][0]}"
                gi += 1
        src_line = (before[1] if before else line) or ""
        print(f"  {uid:>4} L{src_line!s:<4} {ours:<5} {p:<34} | {g[:46]:<46} | {rtl_short(text)}")
    # local-alloc's suggestions: copies between a pseudo and a hard register (the greg dump's RTL
    # is after allocation, so read the flow dump, before it)
    sugg = {}
    for _, t, _ in rtl_insns(os.path.join(work, "t.i.flow"), func):
        t = " ".join(t.split())
        for a, b in re.findall(r"\(set \(reg(?:/\w)*:\w+ (\d+)(?: \$?\w+)?\) \(reg(?:/\w)*:\w+ (\d+)(?: \$?\w+)?\)\)", t):
            a, b = int(a), int(b)
            if a < 32 <= b or b < 32 <= a:
                p, h = (b, a) if a < 32 else (a, b)
                sugg.setdefault(p, set()).add(names[h] if h < 32 else str(h))
    print("  pseudos (number: uses, live insns, calls crossed, deaths, allocator, priority -> hard register;"
          " copies with hard registers):")
    for n in sorted(pseudo):
        q = pseudo[n]
        h = q.get("hard")
        print(f"    {n}: uses {q.get('uses', '?')}, live {q.get('live', '?')}, calls {q.get('calls', '?')}, "
              f"dies {q.get('dies', '?')}, {q.get('block', '?')}, priority {q.get('prio', '?')} -> "
              f"{names[h] if h is not None and h < 32 else h}"
              + (f"; copied with {' '.join(sorted(sugg[n]))}" if n in sugg else ""))
    if gorder:  # global-alloc takes them in this order; each gets the best hard reg free of conflicts
        print("  global allocation order (each: its conflicts; preferences):")
        prev = None
        for n in gorder:
            h = pseudo.get(n, {}).get("hard")
            q = pseudo.get(n, {})
            # what would let it go before the pseudo ahead of it: priority is
            # floor_log2(refs) * refs / live * 10000, so a shorter live range or more references
            flip = ""
            if prev is not None and q.get("uses") and q.get("live") and pseudo.get(prev, {}).get("prio"):
                u, pp = q["uses"], pseudo[prev]["prio"]
                lv_need = (u.bit_length() - 1) * u * 10000 // pp if pp else 0
                r = u
                while r < 4096 and int((r.bit_length() - 1) * r * 10000 / q["live"]) <= pp:
                    r += 1
                flip = (f" [prio {q.get('prio')}; ahead of {prev} ({pp}) with live <= {max(lv_need - 1, 0)}"
                        f" or refs >= {r}]")
            elif q.get("prio") is not None:
                flip = f" [prio {q.get('prio')}]"
            print(f"    {n} -> {names[h] if h is not None and h < 32 else h}: conflicts "
                  f"{' '.join(conflicts.get(n, []))}" + (f"; prefers {' '.join(prefs[n])}" if n in prefs else "") + flip)
            prev = n
    # sched1: the order the first scheduling pass left (before allocation), beside the final one
    s1 = [u for u, t, _ in rtl_insns(os.path.join(work, "t.i.sched"), func) if not t.startswith("(note")]
    print("  sched1 order (uids): " + " ".join(str(u) for u in s1))
    # sched1's memory dependences: a load may move above a store only when alias analysis found
    # no dependence (gcc 2.8 alias.c: two different symbols never alias; an address whose base is
    # unknown, e.g. a pointer argument or a pointer read from memory, aliases every store)
    s1rows = [(u, " ".join(t.split())) for u, t, _ in rtl_insns(os.path.join(work, "t.i.sched"), func)]
    stores = {u for u, t in s1rows if re.match(r"\(insn(?::\w+)? \d+ \d+ \d+ \(set \(mem", t)}
    seen, deps_out = set(), []
    for u, t in sorted(s1rows):  # source order (uids are made in order), not sched1's
        if re.match(r"\(insn(?::\w+)? \d+ \d+ \d+ \(set \(reg[^)]*\) (?:\((?:zero|sign)_extend:\w+ )?\(mem", t):
            links = re.findall(r"\(insn_list(?::(REG_DEP_\w+))? (\d+)", t)
            on = [f"{s}{'' if not k else ' ' + k[8:].lower()}" for k, s in links if int(s) in stores]
            before = sorted(s for s in stores if s in seen)
            if before:
                deps_out.append(f"    load {u}: " + (f"after store {', '.join(on)}" if on else
                                f"no dependence on stores {' '.join(map(str, before[-4:]))} (free to rise)"))
        seen.add(u)
    if deps_out:
        print("  sched1 memory dependences (loads with stores before them):")
        print("\n".join(deps_out))
    print("  final order  (uids): " + " ".join(str(u) for u, t, _ in final))
    # sched2: after register allocation. Its dump logs, per basic block, every insn's priority and
    # the ready list at each cycle (the block is scheduled from its end: T-1 is the last insn)
    for sname, sfile, what in (("sched1", "t.i.sched", "before allocation: pseudos"),
                               ("sched2", "t.i.sched2", "after allocation: hard registers")):
        stext = {u: " ".join(t.split()) for u, t, _ in rtl_insns(os.path.join(work, sfile), func)}
        slog, infunc = [], False
        with open(os.path.join(work, sfile), errors="replace") as f:
            for ln in f:
                if ln.startswith(";; Function "):
                    infunc = ln.split()[2] == func
                elif infunc and ln.startswith(";;"):
                    slog.append(ln.rstrip())
        if not slog:
            continue
        print(f"  {sname} ({what}), per block: priority, dependences, then its log:")
        for ln in slog:
            m = re.match(r";; insn\[\s*(\d+)\]: priority =\s*(-?\d+), ref_count =\s*(\d+)", ln)
            if m:
                u = int(m.group(1))
                t = stext.get(u, "")
                deps = [f"{s}{'' if not k else ' ' + k[8:].lower()}"
                        for k, s in re.findall(r"\(insn_list(?::(REG_DEP_\w+))? (\d+)", t)]
                print(f"    {u:>5} prio {m.group(2):>10}  {rtl_short(t)[:60]:<60} deps {' '.join(deps) or '-'}")
            elif "basic block" in ln or "ready list" in ln or "launching" in ln or "blocking" in ln:
                print("      " + ln[3:].strip())
    # cse: memory loads cse merged (the "reload with no store between" wall): load counts per address
    def loads(path):
        cnt = {}
        for u, t, _ in rtl_insns(path, func):
            t = " ".join(t.split())
            m = re.match(r"\(insn(?::\w+)? \d+ \d+ \d+ \(set \(reg[^)]*\) (?:\((?:zero|sign)_extend:\w+ )?\(mem[^ ]*:\w+ ", t)
            if not m:
                continue
            i = j = m.end()  # the address: one balanced expression
            if t[i] == "(":
                depth = 0
                for j in range(i, len(t)):
                    depth += {"(": 1, ")": -1}.get(t[j], 0)
                    if depth == 0:
                        break
                j += 1
            else:
                while j < len(t) and t[j] not in ") ":
                    j += 1
            key = re.sub(r"\(reg(?:/\w)*:SI (\d+)(?: \w+)?\)", r"r\1", t[i:j])
            cnt[key] = cnt.get(key, 0) + 1
        return cnt
    before_cse = loads(os.path.join(work, "t.i.rtl"))
    after_cse = loads(os.path.join(work, "t.i.cse"))
    merged = [(k, v, after_cse.get(k, 0)) for k, v in before_cse.items() if after_cse.get(k, 0) < v]
    print(f"  loads: {sum(before_cse.values())} before cse, {sum(after_cse.values())} after, "
          f"{len(merged)} address(es) merged")
    if merged:
        print("  loads cse merged (address: before -> after):")
        for k, v, a in merged:
            print(f"    {k[:80]}: {v} -> {a}")
    # cse's paths: it processes extended blocks, following jumps (-fcse-follow-jumps); a value it
    # knows (a load) is reused only along the path it is processing
    order, cse_blocks, infunc = [], [], False  # every RTL element (notes and labels too), in order
    with open(os.path.join(work, "t.i.cse"), errors="replace") as f:
        for ln in f:
            if ln.startswith(";; Function "):
                infunc = ln.split()[2] == func
                continue
            m = re.match(r";; Processing block from (\d+) to (\d+), (\d+) sets", ln)
            if infunc and m:
                cse_blocks.append(tuple(int(x) for x in m.groups()))
            e = re.match(r"^\((insn|jump_insn|call_insn|note|code_label|barrier)(?::\w+)? (\d+) ", ln)
            if infunc and e:
                order.append([int(e.group(2)), e.group(1) + " " + ln.strip()])
            elif infunc and order and ln.startswith(" "):
                order[-1][1] += " " + ln.strip()
    order = [(u, t) for u, t in order]
    pos = {u: k for k, (u, t) in enumerate(order)}
    if cse_blocks:
        print("  cse's extended blocks (each: the jumps inside it, uid->target, fallen through or "
              "followed; its loads; a load is reused only within one block):")
        for a, b, n in cse_blocks:
            if a in pos and b in pos and pos[a] <= pos[b]:
                span = order[pos[a]:pos[b] + 1]
            else:  # a path that jumped backwards in insn order: list what can be placed
                span = [x for x in order if x[0] in (a, b)]
            jumps = [f"{u}->{(re.findall(r'label_ref (\d+)', t) or ['?'])[0]}"
                     for u, t in span[:-1] if t.startswith("jump_insn")]
            lds = [u for u, t in span if t.startswith("insn")
                   and re.search(r"\(set \(reg[^)]*\) (?:\(\w+_extend:\w+ )?\(mem", t)]
            print(f"    {a}..{b} ({n} sets): jumps {' '.join(jumps) or '-'}; loads {' '.join(map(str, lds)) or '-'}")
    # combine (-df before it, -dc after): which insns it merged away and which it rewrote
    def pats(path):
        out = {}
        for u, t, _ in rtl_insns(path, func):
            t = re.sub(r"^\((?:insn|jump_insn|call_insn)(?::\w+)? \d+ \d+ \d+ ", "", " ".join(t.split()))
            out[u] = re.split(r" -?\d+ (?=\{|\(nil|\(insn_list|\(expr_list)", t, 1)[0][:110]
        return out
    for title, a, b in (("cse (expand's insns it deleted or rewrote)", "t.i.rtl", "t.i.cse"),
                        ("combine (insns merged into a later one, and insns rewritten)", "t.i.flow", "t.i.combine")):
        pre, post = pats(os.path.join(work, a)), pats(os.path.join(work, b))
        crows = []
        for u in sorted(pre):
            if u not in post:
                crows.append(f"    {u} gone: {pre[u]}")
            elif post[u] != pre[u]:
                crows.append(f"    {u} rewritten: {pre[u]}\n      -> {post[u]}")
        if crows:
            print(f"  {title}; uids as in the rows above:")
            print("\n".join(crows[:60]))
    # the loop pass's decisions (-dL): invariants moved out, bivs, givs and what became of them
    with open(os.path.join(work, "t.i.loop"), errors="replace") as f:
        ltxt = f.read().split(f";; Function {func}\n", 1)[-1].split(";; Function ", 1)[0]
    keep = re.compile(r"^(Loop from|Insn \d+:|Reg \d+:|Biv |giv |Cannot |Loop unrolling)")
    lrows = [ln for ln in ltxt.splitlines() if keep.match(ln)]
    if lrows:
        print("  loop pass (invariants moved out, bivs, givs and their fate):")
        print("\n".join("    " + ln for ln in lrows[:80]))
        # gcc 2.8.1 loop.c strength_reduce: a giv is left alone ("not worth while") when
        # lifetime * threshold * benefit < insn_count and its biv is not reversed
        print("  reduction rule (loop.c): reduced only if lifetime * threshold * benefit >= the loop's "
              "real insns (benefit after copy/add costs; a reversed biv's givs are always reduced)")
        for chunk in re.split(r"(?m)^(?=Loop from )", ltxt):
            m = re.match(r"Loop from (\d+) to (\d+): (\d+) real insns", chunk)
            if not m:
                continue
            nw = [(int(a), int(b), int(c)) for a, b, c in
                  re.findall(r"giv of insn (\d+) not worth while, (-?\d+) vs (\d+)", chunk)]
            givs = re.findall(r"Insn (\d+): (?:giv reg \d+|dest address) src reg \d+ benefit (-?\d+) used \d+ "
                              r"lifetime (\d+)", chunk)
            th = ""
            for ins, x, y in nw:
                for g, ben, life in givs:
                    if int(g) == ins and int(ben) * int(life):
                        th = f"; threshold about {x // (int(ben) * int(life)) if x else '?'} (from insn {ins}: {x} vs {y})"
            print(f"    loop {m.group(1)}..{m.group(2)}: {m.group(3)} real insns{th}")
            # invariants (move_movables): moved when threshold * savings * lifetime >= the real insns
            # (doubled for a register already moved out of an inner loop; a call in the loop halves
            # the threshold), or when one it depends on was moved
            for ins, reg, life, rest in re.findall(r"Insn (\d+): regno (\d+) \(life (\d+)\),([^\n]*)", chunk):
                sv = re.search(r"savings (\d+)", rest)
                fate = re.search(r"moved to (\d+)", rest)
                if sv:
                    print(f"      invariant insn {ins} (reg {reg}): savings {sv.group(1)} * life {life} = "
                          f"{int(sv.group(1)) * int(life)}: {'moved' if fate else 'stays (product too small)'}")
            for g, ben, life in givs:
                fate = ("not worth while" if any(i == int(g) for i, _, _ in nw) else
                        "reduced" if re.search(rf"giv at {g} reduced", chunk) else
                        "combined" if re.search(rf"giv at {g} combined", chunk) else "other")
                print(f"      giv insn {g}: benefit {ben}, lifetime {life}, lifetime*benefit "
                      f"{int(ben) * int(life)}: {fate}")
    print(f"  dumps kept in {work}")
    return 0


def permqueue(listfile, minutes):
    with open(listfile) as f:  # lines: FUNC [DRAFT.c] (default: its m2c draft)
        rows = [x.split() for x in f if x.strip()]
    env = dict(os.environ)
    env["PATH"] = BIN + os.pathsep + env.get("PATH", "")
    perm = os.path.join(VENDOR, "decomp-permuter", "permuter.py")
    for row in rows:
        func = row[0]
        seg = func.rsplit("_", 1)[-1]
        draft = row[1] if len(row) > 1 else os.path.join(ROOT, "build", "m2c", seg, func + ".c")
        if not os.path.exists(draft):
            print(f"{func}: no draft", flush=True)
            continue
        d = os.path.join(ROOT, "permuter", func)
        if os.path.isdir(d) and any(n.startswith("output-0-") for n in os.listdir(d)):
            print(f"{func}: already has a score-0 output", flush=True)
            continue
        try:
            permuter_dir(func, draft)
        except SystemExit as e:
            print(f"{func}: setup failed: {e}", flush=True)
            continue
        log = os.path.join(ROOT, "permuter", f"run_{func}.log")
        with open(log, "w") as lf:
            try:
                subprocess.run([sys.executable, perm, d, "--stop-on-zero", "-j1"], stdout=lf,
                               stderr=subprocess.STDOUT, env=env, timeout=60 * minutes,
                               creationflags=FLAGS)
            except subprocess.TimeoutExpired:
                pass
        outs = sorted(n for n in os.listdir(d) if n.startswith("output-"))
        best = min((int(n.split("-")[1]) for n in outs), default=None)
        verdict = ""
        if best == 0:  # the permuter's score is relocation-blind here: check is the judge
            src = next(os.path.join(d, n, "source.c") for n in outs if n.startswith("output-0-"))
            work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
            try:
                with open(src) as sf:
                    status, detail, _ = check_source(func, with_prelude(sf.read()), sfile_of(func), work)
            finally:
                shutil.rmtree(work, ignore_errors=True)
            verdict = f" -> check: {status} {detail}".rstrip()
        print(f"{func}: best score {best if best is not None else '-'}{verdict}", flush=True)
    return 0


def struct_fields(name):
    """{offset: (type, field)} of typedef struct NAME in include/, from its /* 0xNN */ comments."""
    for h in sorted(os.listdir(os.path.join(ROOT, "include"))):
        p = os.path.join(ROOT, "include", h)
        if not h.endswith(".h"):
            continue
        with open(p) as f:
            text = f.read()
        m = re.search(r"typedef (?:struct|union) \w*\s*\{([^{}]*)\}\s*" + re.escape(name) + r"\s*;", text)
        if not m:
            continue
        out = {}
        for fm in re.finditer(r"/\*\s*0x([0-9A-Fa-f]+)\s*\*/\s*([A-Za-z_][\w ]*?)\s*(\**)\s*(\w+)\s*;", m.group(1)):
            out[int(fm.group(1), 16)] = (fm.group(2).strip() + (" " + fm.group(3) if fm.group(3) else ""),
                                         fm.group(4))
        return out
    return None


def m2cfields(cfile, base, struct):
    fields = struct_fields(struct)
    if fields is None:
        sys.exit(f"canon m2cfields: no typedef {struct} with offset comments in include/")
    with open(cfile) as f:
        text = f.read()
    pat = re.compile(r"M2C_FIELD\(\s*" + re.escape(base) + r"\s*,\s*([^,]+?)\s*\*\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)")
    done, kept = 0, 0

    width = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4}

    def sub(m):
        nonlocal done, kept
        typ, off = m.group(1).strip(), int(m.group(2), 0)
        f = fields.get(off)
        # a store (the cast is assigned to) is the same sb/sh/sw whatever the sign: same width will do
        store = re.match(r"\s*=[^=]", new_text[m.end():m.end() + 3])
        if f and (f[0] == typ or (store and typ in width and width.get(f[0]) == width[typ]
                                  and not typ.startswith("f") and not f[0].startswith("f"))):
            done += 1
            return f"{base}->{f[1]}"
        kept += 1
        return m.group(0)
    new_text = text
    new = pat.sub(sub, text)
    if done:
        with open(cfile, "w", newline="\n") as f:
            f.write(new)
    print(f"canon m2cfields: {cfile}: {done} became fields of {struct}, {kept} left (another type)")
    return 0


def refield(log, pairs):
    """Rename OLD to NEW on the lines the build LOG says have no member OLD."""
    names = dict(p.split("=", 1) for p in pairs)
    where = {}
    with open(log, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = re.sub(r"^\S+: cc1: ", "", line.strip())
            m = re.match(r"(.+?\.c(?:pp)?):(\d+): (?:structure|union|`[^']*') has no member named `(\w+)'", line)
            if m and m.group(3) in names:
                where.setdefault(m.group(1), {}).setdefault(int(m.group(2)), set()).add(m.group(3))
                continue
            m = re.match(r"(.+?\.c(?:pp)?):(\d+): (incompatible types|invalid operands|aggregate value used)", line)
            if m:
                where.setdefault(m.group(1), {}).setdefault(int(m.group(2)), set()).add(None)
    total, missed = 0, 0
    for cfile, lines in where.items():
        with open(cfile, encoding="utf-8") as f:
            text = f.read().split("\n")
        for n, olds in lines.items():
            bare = None in olds
            if bare:
                # the union itself used as its old scalar: the bare OLDs on the line that the map names
                olds = {o for o in names if re.search(r"(->|\.)" + re.escape(o) + r"\b(?![.\[])", text[n - 1])}
            for old in olds:
                # a gone member is renamed wherever it is (`unk438[i]` too); a bare union only alone
                new, k = re.subn(r"(->|\.)" + re.escape(old) + (r"\b(?![.\[])" if bare else r"\b"),
                                 r"\g<1>" + names[old].replace("\\", r"\\"), text[n - 1])
                if k:
                    text[n - 1], total = new, total + k
                else:
                    missed += 1
                    print(f"canon refield: {cfile}:{n}: no ->{old} or .{old} on the line")
        with open(cfile, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(text))
    print(f"canon refield: {total} uses renamed in {len(where)} file(s); {missed} not found")
    return 0


def nm_errors(name):
    """One src file through cpp and cc1 with NON_MATCHING, as nonmatching compiles it: its error lines."""
    work = tempfile.mkdtemp(prefix="canon_nm1_", dir=os.path.join(ROOT, "build"))
    try:
        tc = toolchain_for(stem_of(name))
        ifile, sout = os.path.join(work, "f.i"), os.path.join(work, "f.s")
        rc, out, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
                            "-D__GNUC__=2", "-DNON_MATCHING", os.path.join(ROOT, "src", name), ifile])
        if not rc:
            lf(ifile)
            rc, out, err = cc1(ifile, sout, tc=tc)
        return [x for x in err.splitlines() if re.search(r"\.c(?:pp)?:\d+: ", x) and "warning:" not in x]
    finally:
        shutil.rmtree(work, ignore_errors=True)


def fields_settle(pairs, log, multi=None, danger=None):
    """Lines refield over-renamed: each starts again from HEAD's text and the choices for its
    ->OLD/.OLD occurrences (left, or each NEW the pairs give OLD) are compiled until the line compiles. MULTI
    (fields batch: OLD -> {struct: NEW}) lets an OLD have several NEWs, narrowed by base_type where it reads;
    DANGER (OLD -> NEWs another batch struct also holds) narrows an unread one."""
    danger = danger or {}
    targets = {}
    for old, new in pairs:
        targets.setdefault(old, [])
        if new not in targets[old]:
            targets[old].append(new)
    news = {n for _, n in pairs}
    nonmatching(log)
    bad = {}
    with open(log, encoding="utf-8", errors="replace") as f:
        heads = sorted({m.group(0) for m in re.finditer(r"[\w.-]+\.h:\d+", f.read())})
    if heads:  # a broken header: no trial below could be read
        print(f"canon fields: settle: stopped, the errors name headers: {' '.join(heads[:6])}")
        return False
    with open(log, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.match(r"(?:\S+: cc1: )?(.+?\.c(?:pp)?):(\d+): .*has no member named `(\w+)'", line.strip())
            if m and (m.group(3) in targets or m.group(3) in news):
                bad.setdefault(os.path.basename(m.group(1)), set()).add(int(m.group(2)))
    occ_re = re.compile(r"(->|\.)(" + "|".join(re.escape(o) for o in sorted(targets, key=len, reverse=True)) + r")\b")
    rc, changed, _ = run(["git", "-C", ROOT, "diff", "--name-only", "HEAD", "--", "src"])
    for p in changed.split():
        bad.setdefault(os.path.basename(p), set())
    fixed, left = 0, []
    for name, lines in sorted(bad.items()):
        path = os.path.join(ROOT, "src", name)
        rc, base, _ = run(["git", "-C", ROOT, "show", f"HEAD:src/{name}"])
        with open(path, encoding="utf-8") as f:
            cur = f.read().split("\n")
        base = base.replace("\r\n", "\n").split("\n")
        if rc or len(base) != len(cur):
            left += [f"{name}:{n} (no HEAD text of the same length)" for n in sorted(lines)]
            continue
        # a changed line with two or more occurrences may hold another struct's, renamed by refield
        lines = lines | {k + 1 for k in range(len(cur)) if cur[k] != base[k] and len(occ_re.findall(base[k])) > 1}
        todo = {}
        cache = {"olds": multi or {}}  # a chain's links still carry their old names in HEAD's text
        for n in sorted(lines):
            occ = list(occ_re.finditer(base[n - 1]))
            if not multi and any(len(targets[o.group(2)]) > 1 for o in occ):
                left.append(f"{name}:{n} (an OLD with two NEWs: run one struct at a time)")
                continue
            choices = []
            for o in occ:
                cands = targets[o.group(2)]
                if multi and len(cands) > 1:  # its declared type, when readable, names the one NEW (or none)
                    t = base_type(base, n, o.start(1), {s for d in multi.values() for s in d}, cache)
                    if t is not None:
                        cands = [multi[o.group(2)][t]] if t in multi.get(o.group(2), {}) else []
                    else:  # unread: never a NEW another batch struct holds (it would compile there too)
                        cands = [c for c in cands if c not in danger.get(o.group(2), set())]
                choices.append([None] + cands)
            count = 1
            for c in choices:
                count *= len(c)
            if not occ or len(occ) > 8 or count > 256:
                left.append(f"{name}:{n} ({len(occ)} occurrences, {count} combinations)")
                continue
            combos = list(itertools.product(*choices))
            combos.sort(key=lambda c: sum(x is not None for x in c))  # fewest renamed first
            todo[n] = (occ, combos, cur[n - 1])
        trial = 0
        while todo and trial < 256:
            tried = []
            for n, (occ, combos, _) in todo.items():
                if trial >= len(combos):
                    continue
                s = base[n - 1]
                for k in range(len(occ) - 1, -1, -1):
                    if combos[trial][k] is not None:
                        s = s[:occ[k].start(2)] + combos[trial][k] + s[occ[k].end(2):]
                cur[n - 1] = s
                tried.append(n)
            if not tried:
                break
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(cur))
            failing = {int(m.group(1)) for m in (re.search(r"\.c(?:pp)?:(\d+): ", e) for e in nm_errors(name)) if m}
            for n in tried:
                last = n  # cc1 names a statement's last line
                while last < len(cur) and last - n < 12 and not re.search(r"[;{}]\s*(?:/\*.*)?$", cur[last - 1]):
                    last += 1
                if not any(k in failing for k in range(n, last + 1)):
                    del todo[n]
                    fixed += 1
            trial += 1
        for n, (_, _, before) in todo.items():
            cur[n - 1] = before
            left.append(f"{name}:{n} (no subset compiles)")
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(cur))
    print(f"canon fields: settle: {fixed} lines settled" + (f"; left: {', '.join(left)}" if left else ""))
    return not left


PLACEHOLDER = re.compile(r"unk[0-9A-Fa-f]+|arg\d+")
C_PIECES = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)


def comment_word(olds):
    """The regex for any of OLDS named in a comment: a placeholder bare; another word only where
    the comment writes it as code (`OLD`, OLD->, OLD.x, OLD[, OLD's), never the word `a` of `a dead set`.
    The match is OLD itself."""
    place = [re.escape(o) for o in olds if PLACEHOLDER.fullmatch(o)]
    words = [re.escape(o) for o in olds if not PLACEHOLDER.fullmatch(o)]
    alts = []
    if place:
        alts.append(r"(?<![\w>.])(?:" + "|".join(sorted(place, key=len, reverse=True)) + r")\b")
    if words:
        w = "|".join(sorted(words, key=len, reverse=True))
        alts.append(r"(?<![\w>.])(?:" + w + r")(?=->|\.\w|\[|'s\b)")
        alts.append(r"(?<=`)(?:" + w + r")(?=`)")
    return re.compile("|".join(alts) if alts else r"(?!x)x")


def sub_code_comments(text, code, comment):
    """TEXT with CODE(s) applied to its code, COMMENT(s) to its comments, string and character literals left
    alone."""
    out, at = [], 0
    for m in C_PIECES.finditer(text):
        out.append(code(text[at:m.start()]))
        piece = m.group(0)
        out.append(comment(piece) if piece.startswith("/") else piece)
        at = m.end()
    out.append(code(text[at:]))
    return "".join(out)


def params(pairs_file):
    """Rename functions' parameters by PAIRS' `FUNC OLD NEW` lines."""
    with open(pairs_file, encoding="utf-8") as f:
        rows = [l.split()[:3] for l in f if l.strip() and not l.lstrip().startswith(("#", "re2_rom"))]
    rows = [r for r in rows if len(r) == 3]
    texts, macros = {}, set()
    for d in ("include", "src"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if n.endswith((".c", ".cpp", ".h")):
                with open(os.path.join(ROOT, d, n), encoding="utf-8") as f:
                    texts[f"{d}/{n}"] = f.read()
    for p, t in texts.items():
        if p.startswith("include/"):
            macros |= set(re.findall(r"^\s*#\s*define\s+(\w+)", t, re.M))
    # `f(...) {`, or K&R: `f(a, b)`, the parameters' declarations, `{`
    head = r"^[A-Za-z_][\w \*]*?\**\b{}\(([^)]*)\)(?: \{{\n|\n(?:[^\n;{{}}]+;[^\n]*\n)+\{{\n)"
    done, refused = 0, []
    funcs = {}
    for func, old, new in rows:
        funcs.setdefault(func, {})[old] = new
    for func, names in funcs.items():
        where = [(p, m) for p, t in texts.items() if p.startswith("src/")
                 for m in re.finditer(head.format(re.escape(func)), t, re.M)]
        if len(where) != 1:
            refused += [f"{func} {old}: {len(where)} definitions" for old in names]
            continue
        path, m = where[0]
        t = texts[path]
        end = re.compile(r"^\}", re.M).search(t, m.end())
        body = t[m.start():end.end()]
        plist = [x.strip() for x in m.group(1).split(",")]
        file_macros = set(re.findall(r"^\s*#\s*define\s+(\w+)", t, re.M))
        codes = []  # a member of that name (`p->x0`), a label or a word in a comment is no clash
        sub_code_comments(body, lambda s: codes.append(s) or s, lambda s: s)
        not_label = r"(?<!->)(?<!\.)(?<!\bgoto )\b{}\b(?!:\s*\n)"
        code = " ".join(codes)
        go = {}
        for old, new in names.items():
            if not re.search(not_label.format(re.escape(old)), code):
                refused.append(f"{func} {old}: not in the function")
            else:
                go[old] = new
        while True:  # a name that stays blocks the one that would take it, and so on down the chain
            bad = [o for o, n in go.items() if n in macros or n in file_macros or list(go.values()).count(n) > 1
                   or (n not in go and re.search(not_label.format(re.escape(n)), code))]
            if not bad:
                break
            for o in bad:
                refused.append(f"{func} {o}->{go.pop(o)}: already in the function, a macro, or given twice")
        if not go:
            continue
        olds = "|".join(sorted(map(re.escape, go), key=len, reverse=True))
        word = re.compile(not_label.format(f"({olds})"))
        saids = [(comment_word([o]), n) for o, n in go.items()]

        def said(s):
            """The comment S with the names said as code (or a placeholder's, bare) changed, in one pass."""
            spots = sorted((k.start(), k.end(), n) for w, n in saids for k in w.finditer(s))
            out, i = [], 0
            for a, b, n in spots:
                if a >= i:
                    out += [s[i:a], n]
                    i = b
            return "".join(out) + s[i:]
        body = sub_code_comments(body, lambda s: word.sub(lambda k: go[k.group(1)], s), said)
        above = t[:m.start()]  # the comment block right above the definition
        cm = re.search(r"/\*(?:(?!\*/).)*\*/\s*\n$", above, re.S)
        if cm:
            above = above[:cm.start()] + said(cm.group(0))
        texts[path] = above + body + t[end.end():]
        at = {}
        for old, new in go.items():
            pos = next((i for i, x in enumerate(plist) if re.search(r"\b" + re.escape(old) + r"\s*$", x)), None)
            if pos is not None:
                at[pos] = (old, new)
        # prototypes: FUNC(...); naming OLD at the same position
        proto = re.compile(r"^[ \t]*(?:extern\s+|static\s+)?(?:const\s+)?(?:struct\s+|unsigned\s+)?(\w+)[\s\*]+"
                           + re.escape(func) + r"\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*;", re.M)

        def fix(pm):  # a declaration, never a call (`return f(x);`, `else f(x);`)
            if pm.group(1) in ("return", "else", "do", "case", "goto", "sizeof"):
                return pm.group(0)
            ps = pm.group(2).split(",")
            for pos, (old, new) in at.items():
                if pos < len(ps):
                    ps[pos] = re.sub(r"\b" + re.escape(old) + r"(\s*)$", new + r"\1", ps[pos])
            return pm.group(0)[:pm.start(2) - pm.start(0)] + ",".join(ps) + pm.group(0)[pm.end(2) - pm.start(0):]
        for p, tt in list(texts.items()):
            texts[p] = proto.sub(fix, tt)
        done += len(go)
    for p, t in texts.items():
        with open(os.path.join(ROOT, p), encoding="utf-8") as f:
            was = f.read()
        if t != was:
            with open(os.path.join(ROOT, p), "w", encoding="utf-8", newline="\n") as f:
                f.write(t)
    print(f"canon params: {done} parameters and locals renamed, {len(refused)} refused")
    for r in refused:
        print("  refused: " + r)
    nonmatching(os.path.join(ROOT, "build", "canon_params.log"))
    return 0


def names_batch(files, dry=False):
    """Files of names checked and applied: see the usage line."""
    kinds = ("params", "data", "types", "functions")
    got = {k: {} for k in kinds}  # OLD (params: (FUNC, OLD)) -> (NEW, where)
    faults = []
    for path in files:
        kind = None
        with open(path, encoding="utf-8") as f:
            for i, ln in enumerate(f, 1):
                where = f"{os.path.basename(path)}:{i}"
                if ln.startswith("## "):
                    kind = ln[3:].strip()
                    if kind not in kinds:
                        print(f"canon names: {where}: no section is called {kind!r}")
                        return 2
                    continue
                w = ln.split("#")[0].split()
                if not w:
                    continue
                want = 3 if kind == "params" else 2
                if kind is None or len(w) != want:
                    faults.append(f"{where}: not read: {ln.strip()[:80]}")
                    continue
                key = (w[0], w[1]) if kind == "params" else w[0]
                was = got[kind].get(key)
                if was and was[1].startswith(os.path.basename(path) + ":") and was[0] != w[-1]:
                    faults.append(f"{where}: {w[-2]} also named {was[0]} at {was[1]}")
                    continue
                got[kind][key] = (w[-1], where)
    word = re.compile(r"[A-Za-z_]\w*")
    in_code, words = set(), set()
    for d in ("src", "include"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if n.endswith((".c", ".cpp", ".h", ".s")):
                with open(os.path.join(ROOT, d, n), encoding="utf-8", errors="replace") as f:
                    t = f.read()
                words.update(word.findall(t))
                sub_code_comments(t, lambda s: in_code.update(word.findall(s)) or s, lambda s: s)
    used = set(in_code)  # a word only comments use is free: they name rspbootTextStart before the code does
    for n in ("undefined_syms.txt", "symbol_addrs_ida.txt", "symbol_addrs.txt", "renames.txt"):
        with open(os.path.join(ROOT, n), encoding="utf-8", errors="replace") as f:
            used.update(word.findall(f.read()))
    at = {}  # a data symbol's address -> its full names
    for s in in_code:
        m = re.fullmatch(r"D_([0-9A-F]{8})\w*", s)
        if m:
            at.setdefault(m.group(1), set()).add(s)
    done = dict(rename_pairs())
    pairs, taken = {}, {}
    for kind in ("data", "types", "functions"):
        for old, (new, where) in got[kind].items():
            if new == "-":
                continue
            m = re.fullmatch(r"D_([0-9A-F]{8})", old) if kind == "data" else None
            if m and old not in in_code:
                full = at.get(m.group(1), set())
                if len(full) != 1:
                    faults.append(f"{where}: {old}: {len(full)} symbols at that address")
                    continue
                old = next(iter(full))
            bad = []
            if old not in in_code:
                bad.append("not in the tree's code")
            if old in done:
                bad.append(f"already renamed {done[old]}")
            if not word.fullmatch(new) or new in C_KEYWORDS:
                bad.append("not a C identifier")
            if len(new) > 40:
                bad.append(f"{len(new)} characters")
            if new in used:
                bad.append("already a word in the tree's code")
            if re.search(r"_[0-9A-F]{8}", new):
                bad.append("looks like an address name")
            if taken.get(new, old) != old:
                bad.append(f"also given to {taken[new]}")
            if pairs.get(old, new) != new:
                bad.append(f"also named {pairs[old]}")
            if bad:
                faults.append(f"{where}: {old} -> {new}: " + "; ".join(bad))
                continue
            taken[new], pairs[old] = old, new
    bare = {}
    for old, new in pairs.items():  # the bare address in comments, when only one symbol is there
        m = re.fullmatch(r"(D_([0-9A-F]{8}))_\w+", old)
        if m and m.group(1) in words and m.group(1) not in in_code and at[m.group(2)] == {old} \
                and m.group(1) not in done:
            bare[m.group(1)] = new
    prows = [f"{fn} {old} {new}" for (fn, old), (new, _) in got["params"].items() if new != "-"]
    print(f"canon names: {len(prows)} parameters, {len(pairs)} data, types and functions (+ {len(bare)} bare forms "
          f"in comments), {len(faults)} faults")
    for x in faults:
        print("  " + x)
    if dry:
        return 0
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    pfile = os.path.join(ROOT, "build", "canon_names_params.txt")
    with open(pfile, "w", newline="\n") as f:
        f.write("".join(r + "\n" for r in prows))
    if prows:
        params(pfile)  # by the functions' old names, so before rename
    with open(os.path.join(ROOT, "renames.txt"), "a", newline="\n") as f:
        f.write("".join(f"{o} {n}\n" for o, n in list(pairs.items()) + list(bare.items())))
    return rename()


def comments(base, apply_file=None):
    """Words a rename changed inside comments since commit BASE: src/ and include/ files, a line
    diff, then the paired lines token by token; a one-word substitution inside a comment whose old word is no
    placeholder and no renames.txt name is listed `FILE:LINE:COL OLD NEW | text`. With APPLY_FILE: OLD put back
    at each row that file lists (the list read and cut by hand first)."""
    import bisect
    import difflib
    if apply_file:
        with open(apply_file, encoding="utf-8") as f:
            rows = [re.match(r"(\S+?):(\d+):(\d+) (\w+) (\w+)", l) for l in f if not l.startswith("#")]
        todo = {}
        for r in filter(None, rows):
            todo.setdefault(r.group(1), []).append((int(r.group(2)), int(r.group(3)), r.group(4), r.group(5)))
        put = 0
        for path, items in todo.items():
            with open(os.path.join(ROOT, path), encoding="utf-8") as f:
                lines = f.read().split("\n")
            for ln, col, old, new in sorted(items, reverse=True):
                s = lines[ln - 1]
                if s[col:col + len(new)] != new:
                    print(f"canon comments: {path}:{ln}:{col} no {new} there; left")
                    continue
                lines[ln - 1] = s[:col] + old + s[col + len(new):]
                put += 1
            with open(os.path.join(ROOT, path), "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(lines))
        print(f"canon comments: {put} old words put back in {len(todo)} files")
        return 0
    renamed = {o for o, _ in rename_pairs()}
    got = subprocess.run(["git", "diff", "--name-only", base, "--", "src", "include"], cwd=ROOT,
                         capture_output=True, text=True, creationflags=FLAGS)
    if got.returncode:  # an unknown BASE read as "0 words"
        print(f"canon comments: git does not know {base}: {got.stderr.strip()[:200]}")
        return 2
    files = got.stdout.split()
    count, unpaired = {}, []
    for path in files:
        if not path.endswith((".c", ".cpp", ".h")) or not os.path.exists(os.path.join(ROOT, path)):
            continue
        was = subprocess.run(["git", "show", f"{base}:{path}"], cwd=ROOT, capture_output=True,
                             creationflags=FLAGS)
        if was.returncode:
            continue
        a = was.stdout.decode("utf-8", "replace").split("\n")
        with open(os.path.join(ROOT, path), encoding="utf-8") as f:
            text = f.read()
        b = text.split("\n")
        spans = [(m.start(), m.end()) for m in C_PIECES.finditer(text) if m.group(0).startswith("/")]
        starts = [s for s, _ in spans]
        first, at = [], 0
        for line in b:
            first.append(at)
            at += len(line) + 1
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if tag == "replace" and i2 - i1 != j2 - j1:
                unpaired.append(f"{path}:{j1 + 1}")
            if tag != "replace" or i2 - i1 != j2 - j1:
                continue
            for i, j in zip(range(i1, i2), range(j1, j2)):
                ta, tb = re.findall(r"\w+|\s+|[^\w\s]", a[i]), re.findall(r"\w+|\s+|[^\w\s]", b[j])
                if len(ta) != len(tb):
                    unpaired.append(f"{path}:{j + 1}")
                    continue
                col = 0
                for x, y in zip(ta, tb):
                    if x != y and re.fullmatch(r"\w+", x) and re.fullmatch(r"\w+", y) \
                            and not PLACEHOLDER.fullmatch(x) and x not in renamed:
                        pos = first[j] + col
                        k = bisect.bisect_right(starts, pos) - 1
                        if k >= 0 and spans[k][0] <= pos < spans[k][1]:
                            print(f"{path}:{j + 1}:{col} {x} {y} | {b[j].strip()[:150]}")
                            count[(x, y)] = count.get((x, y), 0) + 1
                    col += len(y)
    print(f"canon comments: {sum(count.values())} words in comments changed since {base}, "
          f"{len(count)} pairs: " + ", ".join(f"{x}->{y} {n}" for (x, y), n in
                                             sorted(count.items(), key=lambda kv: -kv[1])))
    if unpaired:
        print(f"canon comments: {len(unpaired)} changed places not read word by word (lines or words added or "
              f"taken out): {' '.join(unpaired[:12])}")
    return 0


def fields_both(pairs, struct_name):
    """(struct, OLD, NEW) for each struct in include/ other than STRUCT that holds both names."""
    members = fields_members()
    return [(s, o, n) for o, n in pairs for s, have in sorted(members.items())
            if s != struct_name and o in have and n in have]


def fields_members(local=False):
    """{struct: its member names} over include/*.h, and src/*.c's own structs with LOCAL.
    Members go to the innermost named struct; an anonymous union or struct belongs to the one around it."""
    members = {}
    files = [("include", n) for n in sorted(os.listdir(os.path.join(ROOT, "include"))) if n.endswith(".h")]
    if local:
        files += [("src", n) for n in sorted(os.listdir(os.path.join(ROOT, "src"))) if n.endswith(C_EXT)]
    for d, n in files:
        with open(os.path.join(ROOT, d, n), encoding="utf-8", errors="replace") as f:
            text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
        stack = []
        for i, line in enumerate(text.split("\n")):
            code = re.sub(r"//.*", "", line).strip()
            m = re.match(r"(?:typedef\s+)?(?:struct|union)\s*(\w*)\s*\{", code)
            if m:  # an anonymous typedef is named by its closing line
                stack.append(m.group(1) or (stack[-1] if stack else f"@{i}"))
                continue
            if code.startswith("}"):
                if stack:
                    top = stack.pop()
                    t = re.match(r"\}\s*(\w+)\s*;", code)
                    if top.startswith("@") and not stack and t:
                        members.setdefault(t.group(1), set()).update(members.pop(top, set()))
                    elif t and stack and stack[-1]:  # `} Random;`: a nested union's own name, its parent's member
                        members.setdefault(stack[-1], set()).add(t.group(1))
                continue
            d = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$", code) or \
                re.search(r"\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\]\s*)*\)", code)
            if stack and d and stack[-1]:
                members.setdefault(stack[-1], set()).add(d.group(1))
    return members


def fields_span(text, struct_name):
    """(start, end): the indexes of STRUCT's first and last definition lines in TEXT's lines, or Nones."""
    start = next((k for k, l in enumerate(text)
                  if re.match(r"typedef (struct|union) " + struct_name + r"\b(?!\s+\w+\s*;)", l)), None)
    end = next((k for k in range(start or 0, len(text)) if re.match(r"\} " + struct_name + r";", text[k])), None) \
        if start is not None else None
    if start is None:  # a named struct nested in a union: its own closing brace ends it
        start = next((k for k, l in enumerate(text)
                      if re.match(r"\s+(?:/\*.*?\*/\s*)?(struct|union) " + struct_name + r" \{", l)), None)
        depth = 0
        for k in range(start if start is not None else len(text), len(text)):
            code = re.sub(r"/\*.*?\*/|//.*", "", text[k])
            depth += code.count("{") - code.count("}")
            if depth == 0:
                end = k
                break
    if start is None:  # an anonymous `typedef struct { ... } NAME;`: back from its closing line
        end = next((k for k, l in enumerate(text) if re.match(r"\}\s*" + struct_name + r"\s*;", l)), None)
        depth = 0
        for k in range(end if end is not None else -1, -1, -1):
            code = re.sub(r"/\*.*?\*/|//.*", "", text[k])
            depth += code.count("}") - code.count("{")
            if depth == 0:
                start = k
                break
    return (start, end) if start is not None and end is not None else (None, None)


def fields_prepare(header, struct_name, pairs, multi=None, lenient=False):
    """STRUCT's definition read and PAIRS checked against it: (have, rerun), its member names
    now and whether PAIRS are already applied, or the refusal as a string. MULTI (fields batch): a struct that
    renames the same OLD in the batch is no refusal here (its own uses fail to compile too); LENIENT: no
    refusal for another struct holding OLD and NEW (fields batch makes it a danger)."""
    names = dict(pairs)
    with open(header, encoding="utf-8") as f:
        text = f.read().split("\n")
    start, end = fields_span(text, struct_name)
    if start is None:
        return f"no struct {struct_name} in {header}"
    both = [] if lenient else \
        [(s, o, n) for s, o, n in fields_both(pairs, struct_name) if s not in (multi or {}).get(o, {})]
    if both:
        return ("refused: another struct holds an OLD and its NEW (a wrong rename there compiles): "
                + "; ".join(f"{s} {o}/{n}" for s, o, n in both))
    block = "\n".join(text[start:end + 1])
    bare_block = re.sub(r"/\*.*?\*/", "", block, flags=re.S)
    i, j = bare_block.find("{"), bare_block.rfind("}")
    inner = bare_block[i + 1:j]
    while re.search(r"\{[^{}]*\}", inner):  # depth 0 only: a nested union's members are not STRUCT's
        inner = re.sub(r"\{[^{}]*\}", " ", inner)
    bare_block = bare_block[:i + 1] + inner + bare_block[j:]
    have = set(re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*;", bare_block)) \
        | set(re.findall(r"\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*[(\[]", bare_block))  # function/array pointers,
    # and arrays of function pointers
    clash = sorted(n for o, n in pairs if n in have and n not in names)
    twice = sorted({n for _, n in pairs if sum(1 for _, x in pairs if x == n) > 1})
    if twice:
        return f"refused: two OLDs given the same NEW {twice}"
    gone = sorted(o for o in names if o not in have)
    rerun = all(o not in have and n in have for o, n in pairs)
    if (clash or gone) and not rerun:
        return f"refused: already members {clash}; not members {gone}"
    return have, rerun


def fields_header(header, struct_name, names, rerun):
    """STRUCT's own member declarations in HEADER renamed by NAMES, and bare mentions in its comments."""
    with open(header, encoding="utf-8") as f:
        text = f.read().split("\n")
    start, end = fields_span(text, struct_name)
    depth = 0
    for k in range(start + 1, end if not rerun else start + 1):
        lead = re.match(r"\s*(?:/\*.*?\*/\s*)?", text[k]).group(0)  # the offset comment
        code, cut, note = text[k][len(lead):].partition("/*")
        depth -= code.count("}")
        for old, new in names.items():
            if depth == 0:  # STRUCT's own member (a nested union's closing `} NAME;` included)
                code = re.sub(r"\b" + old + r"\b(?=\s*(?:\[[^\]]*\]\s*)*;)", new, code, count=1)
                code = re.sub(r"(\(\s*\*\s*)" + old + r"\b(?=\s*(?:\[[^\]]*\]\s*)*\)\s*[(\[])", r"\g<1>" + new, code,
                              count=1)
            # a mention in a comment (not ->old or .old: another struct's field); a word only written as code
            note = comment_word([old]).sub(new, note)
        depth += code.count("{")
        text[k] = lead + code + cut + note
    with open(header, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(text))
    print(f"canon fields: {len(names)} members of {struct_name} " + ("already named (re-run)" if rerun else
                                                                         f"renamed in {header}"))


def fields(header, struct_name, pairs_file):
    """Name STRUCT's members by PAIRS: the definition in HEADER first, then the uses through
    nonmatching's errors and refield, round after round."""
    with open(pairs_file, encoding="utf-8") as f:
        pairs = [l.split()[:2] for l in f if l.strip() and not l.startswith("#")]
    names = dict(pairs)
    prep = fields_prepare(header, struct_name, pairs)
    if isinstance(prep, str):
        print("canon fields: " + prep)
        return 2
    owners = fields_members(local=True)  # before the rename: a bare OLD no other struct has can only be STRUCT's
    fields_header(header, struct_name, names, prep[1])
    log = os.path.join(ROOT, "build", "canon_fields.log")
    left = None
    for rnd in range(1, 5):
        nonmatching(log)
        with open(log, encoding="utf-8", errors="replace") as f:
            errs = f.read()
        left = sorted(set(re.findall(r"has no member named `(\w+)'", errs)) & set(names))
        print(f"canon fields: round {rnd}: {len(left)} old names still used")
        if not left:
            break
        refield(log, [f"{o}={names[o]}" for o in left])
    fields_settle(pairs, log)
    fields_after(struct_name, names, owners)
    if left:
        print(f"canon fields: still used: {' '.join(left)} (read {log})")
    return 1 if left else 0


def fields_after(struct_name, names, owners):
    """After STRUCT's uses: comments that name STRUCT.OLD, then fake_kept.txt's marks."""
    said = 0  # STRUCT.OLD in a comment ("What Obj.unk1A4 points at")
    for d in ("src", "include"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if not n.endswith((".c", ".cpp", ".h")):
                continue
            path = os.path.join(ROOT, d, n)
            with open(path, encoding="utf-8") as f:
                body = f.read()
            new, k = re.subn(r"\b" + struct_name + r"\.(\w+)\b",
                             lambda m: f"{struct_name}.{names.get(m.group(1), m.group(1))}", body)
            k = sum(1 for m in re.finditer(r"\b" + struct_name + r"\.(\w+)\b", body) if m.group(1) in names)
            if k:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(new)
                said += k
    print(f"canon fields: {said} mentions of {struct_name}.OLD in comments renamed")
    kept_path, fixed = os.path.join(ROOT, "canon-decompilation-tools", "fake_kept.txt"), 0
    with open(kept_path, encoding="utf-8") as f:
        kept = f.read().split("\n")
    for k, line in enumerate(kept):
        cols = [c.strip() for c in line.split("|")]
        if len(cols) < 2 or line.startswith("#") or not os.path.exists(os.path.join(ROOT, cols[0])):
            continue
        with open(os.path.join(ROOT, cols[0]), encoding="utf-8") as f:
            body = f.read()
        if cols[1] in body:
            continue
        mark = cols[1]
        for old, new in names.items():
            mark = re.sub(r"(->|\.)" + re.escape(old) + r"\b", r"\g<1>" + new, mark)
        if mark != cols[1] and mark in body:
            kept[k] = line.replace(cols[1], mark, 1)
            fixed += 1
    if fixed:
        with open(kept_path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(kept))
    print(f"canon fields: {fixed} fake_kept.txt lines renamed with their marks")


def fields_read_batch(paths):
    """The `## HEADER STRUCT` sections of PATHS in order: [(header, struct, [(old, new)])];
    `INNER.OLD NEW` lines go to INNER, a struct nested in STRUCT, in the same header. A later file's pair
    replaces an earlier one's for the same struct and OLD; a section with the line `drop` removes its struct."""
    out, dropped, tags = {}, set(), {}

    def tag(header, inner):  # `ovl001` -> SPL_FREE: the struct whose closing line gives it that member name
        if header not in tags:
            tags[header], stack = {}, []
            with open(header, encoding="utf-8") as f:
                text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
            for code in (l.strip() for l in text.split("\n")):
                m = re.match(r"(?:typedef\s+)?(?:struct|union)\s*(\w*)\s*\{", code)
                if m:
                    stack.append(m.group(1))
                elif code.startswith("}") and stack:
                    top, t = stack.pop(), re.match(r"\}\s*(\w+)\s*;", code)
                    if top and stack and t:
                        tags[header].setdefault(t.group(1), set()).add(top)
        got = tags[header].get(inner, set())
        return next(iter(got)) if len(got) == 1 else inner
    for path in paths:
        cur = None
        with open(path, encoding="utf-8") as f:
            for line in f:
                m = re.match(r"##\s+(\S+\.[hc])\s+(\w+)", line)
                if m:
                    cur = (os.path.join(ROOT, m.group(1)), m.group(2))
                    continue
                if line.startswith("## "):  # a section it cannot read is never passed over
                    sys.exit(f"canon fields batch: {path}: not a section: {line.strip()[:100]}")
                code = line.split("#")[0].split()
                if cur is not None and code == ["drop"]:
                    out.pop(cur[1], None)
                    dropped.add(cur[1])
                    continue
                if cur is not None and len(code) == 2 and code[1] == "-":  # one pair out
                    inner, _, old = code[0].rpartition(".")
                    inner = inner and tag(cur[0], inner)
                    if (inner or cur[1]) in out:
                        out[inner or cur[1]][2].pop(old, None)
                    continue
                if cur is None or len(code) != 2 or not re.fullmatch(r"\w+", code[1]):
                    continue
                inner, _, old = code[0].rpartition(".")
                name = inner and tag(cur[0], inner) or cur[1]
                if name in dropped or not re.fullmatch(r"\w+", old):
                    continue
                if name in out and out[name][0] != cur[0]:
                    sys.exit(f"canon fields batch: {name} is in {out[name][0]} and {cur[0]}: batch them apart")
                out.setdefault(name, (cur[0], name, {}))[2][old] = code[1]
    return [(h, s, list(p.items())) for h, s, p in out.values() if p]


def member_types():
    """{member name: the types declared for it} over include/*.h: `TYPE name;`, `TYPE *name[N];`,
    and a nested `struct T { ... } name;`."""
    out = {}
    for h in sorted(os.listdir(os.path.join(ROOT, "include"))):
        if not h.endswith(".h"):
            continue
        with open(os.path.join(ROOT, "include", h), encoding="utf-8", errors="replace") as f:
            text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
        stack = []
        for line in text.split("\n"):
            code = re.sub(r"//.*", "", line).strip()
            m = re.match(r"(?:typedef\s+)?(?:struct|union)\s*(\w*)\s*\{", code)
            if m:
                stack.append(m.group(1))
                continue
            if code.startswith("}"):
                tag = stack.pop() if stack else ""
                t = re.match(r"\}\s*(\w+)\s*(?:\[[^\]]*\]\s*)*;", code)
                if t and stack and tag:
                    out.setdefault(t.group(1), set()).add(tag)
                continue
            d = re.match(r"(?:const\s+|volatile\s+)*(?:struct\s+|union\s+)?(\w+)[\s\*]+(\w+)\s*(?:\[[^\]]*\]\s*)*;$", code)
            if stack and d:
                out.setdefault(d.group(2), set()).add(d.group(1))
    return out


def member_decls(extra=None):
    """{struct: {member: the name of its declared type}} over include/*.h and the text EXTRA (a .c file's own
    structs): a pointer's or an array's element type; a nested
    `struct T {...} name;` gives name T, an anonymous one gives name None."""
    out = {}
    texts = []
    for n in sorted(os.listdir(os.path.join(ROOT, "include"))):
        if n.endswith(".h"):
            with open(os.path.join(ROOT, "include", n), encoding="utf-8", errors="replace") as f:
                texts.append(f.read())
    for text in texts + ([extra] if extra else []):
        text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        stack = []  # [tag, {member: type}]
        for line in text.split("\n"):
            code = re.sub(r"//.*", "", line).strip()
            m = re.match(r"(?:typedef\s+)?(?:struct|union)\s*(\w*)\s*\{", code)
            if m:
                stack.append([m.group(1), {}])
                continue
            if code.startswith("}"):
                if stack:
                    tag, mem = stack.pop()
                    t = re.match(r"\}\s*(\w+)\s*(?:\[[^\]]*\]\s*)*;", code)
                    if tag:
                        out.setdefault(tag, {}).update(mem)
                    if not stack and t:  # a typedef's name
                        out.setdefault(t.group(1), {}).update(mem)
                    elif stack and t:  # a nested block: a member of the one around it
                        stack[-1][1][t.group(1)] = tag or None
                continue
            d = re.match(r"(?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*(\w+)[\s*]+(\w+)\s*"
                         r"(?:\[[^\]]*\]\s*)*;$", code)
            if stack and d:
                stack[-1][1][d.group(2)] = d.group(1)
    return out


BITS_NUM = r"(?:0x[0-9A-Fa-f]+|\d+)[uUlL]*"
BITS_ATOM = r"(?:\((?:u8|u16|u32|s8|s16|s32)\)\s*)?~?\s*(?:" + BITS_NUM + r"|[A-Z][A-Z0-9_]{2,}\b(?!\s*\())"
BITS_CONST = re.compile(r"(?:\((?:u8|u16|u32|s8|s16|s32)\)\s*)?~?\s*\(\s*" + BITS_ATOM + r"(?:\s*\|\s*" + BITS_ATOM +
                        r")*\s*\)|" + BITS_ATOM)
BITS_OP = re.compile(r"\s*(&=|\|=|\^=|&(?![&=])|\|(?![|=])|\^(?!=)|==|!=|=(?!=)|>>=?|<<=?)\s*")


def bits_blank(text):
    """TEXT with its comments, strings and character constants made blanks: every offset and line stays."""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)


def bits_uses(members=None, words=()):
    """Every use of a member with a constant: (file, line, function, struct or "?", member, [(op,
    start, end, constant's text), ...]), offsets into the file's own text. After the first constant the same
    expression goes on: `(x->f & 0x60) == 0x40`, `x->f = (x->f & ~4) | 8`. A member can be nested ("flags.h.lo"); WORDS
    are globals, {name: the files it means this in, or None}, returned with the struct ""."""
    out, types = [], None
    head = re.compile(r"^[A-Za-z_][^;=\n]*?\b(\w+)\s*\([^;]*?\)\s*(?:const\s*)?\{", re.M | re.S)
    names = "|".join(re.escape(m) for m in sorted(members, key=lambda m: (-len(m), m))) if members else r"\w+"
    use = re.compile(r"(->|\.)(" + names + r")\b((?:\s*\[[^\]\n]*\])?)")
    for f in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not f.endswith((".c", ".cpp")):
            continue
        with open(os.path.join(ROOT, "src", f), encoding="utf-8", newline="") as h:
            text = bits_blank(h.read())
        lines, cache = text.split("\n"), {}
        starts = [0]
        for l in lines:
            starts.append(starts[-1] + len(l) + 1)
        heads, copies = [(m.start(), m.group(1)) for m in head.finditer(text)], []
        for m in use.finditer(text):
            ops = bits_chain(text, m.end())
            n = bisect.bisect_right(starts, m.start())
            k = bisect.bisect_right(heads, (m.start(), "~")) - 1
            copy = re.search(r"(?<![\w.>])(\w+)\s*=\s*(?:\(\w+\)\s*)?\*?[\w.>\[\]-]*$", text[starts[n - 1]:m.start()])
            if not ops and not (copy and text[m.end():m.end() + 1] == ";"):
                continue
            owner = base_type(lines, n, m.start() - starts[n - 1], types, cache) or "?"
            where = (heads[k][1], heads[k][0], heads[k + 1][0] if k + 1 < len(heads) else len(text)) if k >= 0 else None
            if ops:
                out.append((f, n, where[0] if where else "?", owner, m.group(2), ops))
            elif where and members:
                copies.append((copy.group(1), where, owner, m.group(2)))
        for word in words:
            for m in re.finditer(r"(?<![\w.>])" + word + r"\b", text) if words[word] is None or f in words[word] else ():
                ops, k = bits_chain(text, m.end()), bisect.bisect_right(heads, (m.start(), "~")) - 1
                if ops:
                    out.append((f, bisect.bisect_right(starts, m.start()), heads[k][1] if k >= 0 else "?", "", word, ops))
        for k, (at, fn) in enumerate(heads if members else []):
            end = heads[k + 1][0] if k + 1 < len(heads) else len(text)
            for var in re.findall(r"\b(\w+)\s*[,)]", text[at:text.find("{", at)]):
                if (fn, var) not in BITS_PARAMS and ("", var) in BITS_PARAMS:
                    copies.append((var, (fn, at, end), *BITS_PARAMS["", var]))
            copies += [(var, (fn, at, end), *what) for (where, var), what in BITS_PARAMS.items() if where == fn]
        for var, (fn, at, end), owner, member in sorted(set(copies)):
            body = text[at:end]
            if any(c != (owner, member) for v, w, *c in copies if v == var and w[1] == at for c in [tuple(c)]) or \
                    (fn, var) not in BITS_PARAMS and re.search(r"(?<![\w.>])" + var + r"\s*=(?!=)(?!\s*(?:\(\w+\)\s*)?"
                                                               r"\*?[\w.>\[\]-]*\b" + re.escape(member) + r"\b)", body):
                continue  # the variable also holds something else in this function
            for m in re.finditer(r"(?<![\w.>])" + var + r"\b", body):
                ops = bits_chain(text, at + m.end())
                if ops:
                    out.append((f, bisect.bisect_right(starts, at + m.start()), fn, owner, member, ops))
    return out


# parameters and locals that hold a flag word: (function or "" for any, name) -> its struct ("" a global's) and word
BITS_PARAMS = {("", "Key"): ("Global", "Key"), ("", "Key_trg"): ("Global", "Key_trg"), ("", "be_flg"): ("PARTS_W", "Be_flg"),
               ("Joint_trans2", "flags"): ("ENEMY_WORK", "Be_flg")}


def bits_chain(text, at):
    """The constants used on the expression that ends at AT: [(op, start, end, text), ...] (bits_uses). It ends at a
    shift: what is or'ed on after it is not of the same word."""
    ops, first = [], at
    while True:
        close = re.match(r"(?:\s*\))+", text[at:at + 40])
        if close and not ops:  # `(a->f | b->f) & 2`, but not `call(a->f) & 2`
            k, depth = first, 1
            while k > 0 and depth:
                k -= 1
                depth += {")": 1, "(": -1}.get(text[k], 0)
            if re.search(r"\w\s*$", text[max(0, k - 40):k]) or not re.search(r"[|&]", text[k:first]) or \
                    re.search(r"&&|\|\|", text[k:first]):
                close = None
        op = BITS_OP.match(text, at + (close.end() if close else 0))
        if op and not ops and op.group(1) in ("|=", "="):
            two = re.compile(r"[^;=]*?\?\s*(" + BITS_CONST.pattern + r")\s*:\s*(" + BITS_CONST.pattern + r")\s*\)*;").match(
                text, op.end())
            if two:
                return [(op.group(1), two.start(g), two.end(g), two.group(g)) for g in (1, 2)]
        con = BITS_CONST.match(text, op.end()) if op else None
        if not con:
            return ops
        ops.append((op.group(1), con.start(), con.end(), con.group(0)))
        if op.group(1).startswith((">>", "<<")):
            return ops
        at = con.end()


def bits_width(owner, member, cache={}):
    """How many bits STRUCT.member has, from its declaration (32 when it is not found)."""
    if not cache:
        cache.update(member_decls())
        cache[""] = {}
        for t, name in re.findall(r"^(?:extern |static |volatile )*([us]\d+) (\w+)(?=[;\[ ])", include_text(), re.M):
            cache[""].setdefault(name, t)
    kind = cache.get(owner, {}).get(member) or ""
    if "." in member:  # a nested one: the last name's own declaration, when all of them agree
        kinds = set(re.findall(r"\b([us]\d+)\s+(?:\w+\s*,\s*)*" + member.rsplit(".", 1)[1] + r"\b", include_text()))
        kind = kinds.pop() if len(kinds) == 1 else ""
    return {"8": 8, "6": 16}.get(kind[-1:], 32) if kind[:1] in "us" else 32


def bits_value(text):
    """(value, bare) of a constant's text: its 32-bit value, None when it holds a name; bare: a number is in it."""
    if re.search(r"(?<![0-9A-Fa-fxX])[A-Z][A-Z0-9_]{2,}", re.sub(BITS_NUM, " ", text)):
        return None, bool(re.search(r"\b" + BITS_NUM, text))
    body = re.sub(r"\((?:u8|u16|u32|s8|s16|s32)\)", "", text)
    return eval(re.sub(r"(?<=[0-9A-Fa-f])[uUlL]+\b", "", body)) & 0xFFFFFFFF, True


BITS_BASES = ((r"\bG\.$", "Global"), (r"\bg->$", "Global"), (r"\bpP_ptr\[\d+\]\.$", "PARTS_W"),
              (r"\bn?em->$", "SND_EMITTER"), (r"\bsv->$", "SYNTH_VOICE"),
              (r"\bpEm->$|\(\*\(ENEMY_WORK \*\*\)\s*&\w+->\w+\)->$", "ENEMY_WORK"))


BITS_HEADERS = ("flags.h", "em_flags.h", "musyx.h")
BITS_WORD = r"(?:\w+(?:\.\w+)+|g[A-Z]\w+|[A-Z]\w+(?= in \w+\.c))(?: in \w+\.c(?:pp)?)?"


def bits_key(one):
    """(struct or "" for a global, word[, FILE]) of `STRUCT.member`, `STRUCT.a.b` or `gWord`, with ` in FILE` or not."""
    word, _in, file = one.partition(" in ")
    return (tuple(word.split(".", 1)) if "." in word else ("", word)) + ((file,) if file else ())


def bits_sections():
    """include/flags.h read: {(struct, member): section}; a section is {"names": {value: name},
    "fields": [(mask, name, {value: name})], "unknown": the bits its comments list}. Its first line is
    `/* STRUCT.member, STRUCT.member in FILE ... */` (in FILE: only there); a NAME_MASK is a field, and the names after it whose value lies in the
    mask are the field's values; `/* 0x20: ... */` is a bit nobody can name; a field whose comment starts `a number` is
    in "numbers" too; `/* values of NAME_MASK: */` goes on with the values of a shared field."""
    out, sec, text, masks = {}, None, "", {}
    for name in BITS_HEADERS:
        if os.path.exists(os.path.join(ROOT, "include", name)):
            with open(os.path.join(ROOT, "include", name), encoding="utf-8") as f:
                text += f.read() + "\n"
    for line in text.split("\n"):
        head = re.match(r"/\* (" + BITS_WORD + "(?:, " + BITS_WORD + r")*)(?=:| \*/|,)", line)
        if head:
            sec = {"names": {}, "fields": [], "unknown": 0, "numbers": set(),
                   "width": bits_width(*bits_key(head.group(1).split(", ")[0])[:2])}
            for one in head.group(1).split(", "):
                out[bits_key(one)] = sec
            continue
        d = re.match(r"#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|0)\b", line)
        u = re.match(r"/\* (0x[0-9A-Fa-f]+): ", line)
        more = re.match(r"/\* values of (\w+_MASK)\b", line)
        if d and sec is not None:
            v = int(d.group(2), 0)
            if d.group(1).endswith("_MASK"):
                sec["fields"].append((v, d.group(1), {}))
                masks[d.group(1)] = (v, "/* a number" in line)
                if "/* a number" in line:
                    sec["numbers"].add(v)
            elif sec["fields"] and v & ~sec["fields"][-1][0] == 0 and line.startswith("#define   "):
                sec["fields"][-1][2][v] = d.group(1)
            else:
                sec["names"].setdefault(v, d.group(1))
        elif u and sec is not None:
            sec["unknown"] |= int(u.group(1), 16)
        elif more and sec is not None:
            sec["fields"].append((masks[more.group(1)][0], more.group(1), {}))
            if masks[more.group(1)][1]:
                sec["numbers"].add(masks[more.group(1)][0])
        elif line.startswith("/* "):
            sec = None  # names of another kind: not put in by machine
    return out


def bits_owner(sections, owner, member, before, file):
    """The section of a use in FILE: its struct's, else by the base's own text BEFORE, else the only one with that member;
    FILE's own section of the word goes before the shared one."""
    known = {k[:2] for k in sections}
    struct = owner if (owner, member) in known else None
    if struct is None:
        struct = next((t for rule, t in BITS_BASES if re.search(rule, before) and (t, member) in known), None)
    if struct is None and (owner == "?" or len(owner) <= 3):
        these = {id(s): k[0] for k, s in sections.items() if k[1] == member and k[2:] in ((), (file,))}
        struct = next(iter(these.values())) if len(these) == 1 else None
    if struct is None:
        return None
    own, shared = sections.get((struct, member, file)), sections.get((struct, member))
    if own is None or shared is None:
        return own or shared
    fields, taken = {f[0] for f in own["fields"]}, own["unknown"]
    return {"names": {**{v: n for v, n in shared["names"].items() if not v & taken}, **own["names"]},
            "fields": own["fields"] + [f for f in shared["fields"] if f[0] not in fields],
            "numbers": own["numbers"] | shared["numbers"], "unknown": own["unknown"] | shared["unknown"], "width": own["width"]}


def bits_spell(value, op, sec):
    """(the names for VALUE, the bits left over) in section SEC under operator OP."""
    names, rest = [], value
    whole = op not in ("&", "&=", "|=", "^=")  # the word itself is written or compared: its numbers are numbers
    number = whole and any(value & m for m in sec["numbers"])
    if value in sec["names"] and not number:
        return [sec["names"][value]], 0
    if op in ("&", "&="):
        for mask, name, _values in sec["fields"]:
            if value == mask:
                return [name], 0
    for mask, name, values in sorted(sec["fields"], key=lambda f: bin(f[0]).count("1")):
        sub = rest & mask
        if mask in sec["numbers"]:
            if whole and sub:
                first, second = (sec["names"], values) if op == "=" else (values, sec["names"])
                names.append(first.get(sub) or second.get(sub) or (f"0x{sub:X}" if sub > 9 else str(sub)))
                rest &= ~mask
            continue
        if not sub and not (op in ("==", "!=") and value == 0 and 0 in values):
            continue
        if op in ("&", "&=") and sub == mask:
            names.append(name)
        elif sub in values:
            names.append(values[sub])
        elif not sub:
            continue
        else:
            loose = [b for b in (1 << i for i in range(32)) if sub & b]
            if not all(b in values for b in loose):
                continue
            names += [values[b] for b in loose]
        rest &= ~mask
    for v in sorted(sec["names"], key=lambda v: (-bin(v).count("1"), v)):
        if v and rest & v == v:
            names.append(sec["names"][v])
            rest &= ~v
    return names, rest


def bits_text(con, op, sec):
    """(the constant CON rewritten with SEC's names or None, the bits still bare)."""
    value, bare = bits_value(con)
    if value is None or not bare or value == 0 and op not in ("==", "!="):
        return None, 0
    cast = re.match(r"\((?:u8|u16|u32|s8|s16|s32)\)\s*", con)
    cast = cast.group(0) if cast else ""
    turned, full = False, (1 << sec["width"]) - 1
    value &= full
    if op in ("&", "&=") and value not in sec["names"]:
        other = ~value & full
        mask = value in [m for m, _n, _v in sec["fields"]]
        if "~" in con or not mask and other and bin(other).count("1") < bin(value).count("1"):
            value, turned = other, True
    names, rest = bits_spell(value, "&=" if turned else op, sec)
    if not names or all(re.match(r"[\dx]", n) for n in names):
        return None, 0 if names else value
    if rest:
        names.append(f"{rest:#x}".replace("0x", "0x").upper().replace("0X", "0x"))
    text = " | ".join(names)
    if turned:
        text = "~" + (f"({text})" if len(names) > 1 else text)
    elif len(names) > 1 and (op in ("&", "|", "^", "==", "!=") or con.startswith("(")):
        text = f"({text})"
    return cast + text, rest


def bits_wrap(line):
    """LINE broken after ` |`, `&&`, `||` or `,` so that no piece is past 120; None when it cannot be."""
    pad = re.match(r"\s*", line).group(0) + "    "
    out = []
    while len(line) > 120:
        code = bits_blank(line)
        cut = max((m.end() for m in re.finditer(r"(?:&&|\|\||,|(?<=[\w)]) \||[^=!<>+\-*/&|^]=) ", code[:121])),
                  default=0)
        if cut <= len(pad):
            return None
        out.append(line[:cut].rstrip())
        line = pad + line[cut:].lstrip()
    return "\n".join(out + [line])


def bits_write(files, dry):
    """The numbers of include/flags.h's words replaced by their names in src/ (FILES: only those), or counted (DRY)."""
    sections = bits_sections()
    words = {}
    for k in sections:
        if not k[0]:
            words[k[1]] = None if len(k) == 2 or k[1] in words and words[k[1]] is None else (words.get(k[1]) or set()) | {k[2]}
    uses = bits_uses(sorted({k[1] for k in sections if k[0]}), words)
    named, bare, left, edits = 0, 0, collections.Counter(), {}
    texts = {}
    for f, n, fn, owner, member, ops in uses:
        if f not in texts:
            with open(os.path.join(ROOT, "src", f), encoding="utf-8", newline="") as h:
                texts[f] = h.read()
        begin = texts[f].rfind("\n", 0, ops[0][1]) + 1
        line = texts[f][begin:ops[0][1]]
        before = line[:line.rfind(member)] if member in line else ""
        sec = bits_owner(sections, owner, member, before, f)
        if sec is None:
            left[f"{owner}.{member}: no section"] += 1
            continue
        field = None  # the field just masked out: what it is compared with is a value of it
        for op, a, b, con in ops:
            if op.startswith((">>", "<<")):
                continue
            value, number = bits_value(con)
            if op == "&":
                field = next((f for f in sec["fields"] if con == f[1] or value == f[0]), None)
            elif field and op in ("==", "!=") and number and value in field[2]:
                named += 1
                edits.setdefault(f, []).append((a, b, field[2][value]))
                continue
            elif field and op in ("==", "!=") and field[0] in sec["numbers"]:
                continue
            if value is None and not number:
                named += 1
                continue
            text, rest = bits_text(con, op, sec)
            if text is None and not rest:
                continue  # a plain 0
            if text is None or rest:
                bare += 1
                for bit in (1 << i for i in range(32)):
                    if rest & bit and not sec["unknown"] & bit and not any(m & bit for m in sec["numbers"]):
                        left[f"{owner}.{member} {bit:#x}"] += 1
            if text is not None and text != con:
                named += not rest
                edits.setdefault(f, []).append((a, b, text))
    if not dry:
        for f, es in sorted(edits.items()):
            if files and f not in files and "src/" + f not in files:
                continue
            text = texts[f]
            for a, b, new in sorted(es, reverse=True):
                text = text[:a] + new + text[b:]
            old, new_lines = set(texts[f].split("\n")), []
            for line in text.split("\n"):
                if len(line) > 120 and line not in old:
                    cut = bits_wrap(line)
                    if cut is None:
                        print(f"canon bits: by hand, past 120: {f}: {line.strip()[:100]}")
                    line = cut or line
                new_lines.append(line)
            with open(os.path.join(ROOT, "src", f), "w", encoding="utf-8", newline="") as h:
                h.write("\n".join(new_lines))
        print(f"canon bits: {sum(len(e) for e in edits.values())} numbers named in {len(edits)} files")
    call = re.compile(r"\b(Flg_(?:ck|on|off))\((?:[^(),]|\([^()]*\))+,\s*(" + BITS_NUM + r"|[A-Z][A-Z0-9_]{2,})\)")
    for f in sorted(os.listdir(os.path.join(ROOT, "src"))):  # the numbered event flags (include/event_flags.h)
        if f.endswith((".c", ".cpp")):
            with open(os.path.join(ROOT, "src", f), encoding="utf-8") as h:
                for m in call.finditer(bits_blank(h.read())):
                    named += not m.group(2)[0].isdigit()
                    bare += m.group(2)[0].isdigit()
                    if m.group(2)[0].isdigit():
                        left[f"{m.group(1)} with {m.group(2)} in {f}"] += 1
    return named, bare, left


def bits_left(word):
    """Every word in src/ still tested, set or cleared with a bare number (bits left), or the lines of WORD."""
    use = re.compile(r"([A-Za-z_][\w.>\[\]-]*?)\)*\s*(&=|\|=|\^=|&(?!&)|\|(?!\|))\s*(~?\(?(?:\(\w+\)\s*)?~?" + BITS_NUM + r")\b")
    lines, nums = collections.defaultdict(list), collections.defaultdict(collections.Counter)
    for f in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not f.endswith((".c", ".cpp")):
            continue
        with open(os.path.join(ROOT, "src", f), encoding="utf-8") as h:
            code = bits_blank(h.read())
        for n, line in enumerate(code.split("\n"), 1):
            for m in use.finditer(line) if len(line) < 400 else ():
                name = re.sub(r"\[[^\]]*\]", "[]", m.group(1))
                path = re.split(r"->|\.", name, maxsplit=1)
                name = path[1] if len(path) > 1 else f"{name} in {f}"
                lines[name].append(f"  {f}:{n}: {line.strip()[:130]}")
                nums[name][m.group(2)[0] + m.group(3)] += 1
    if word:
        print("\n".join(lines[word]) or f"canon bits left: no use of {word} with a bare number")
        return 0
    print(f"canon bits left: {sum(map(len, lines.values()))} uses of {len(lines)} words with a bare number (a word used "
          "with several single bits is a flag word; angles, colours and counters are numbers)")
    for name in sorted(lines, key=lambda k: (-len(lines[k]), k))[:150]:
        print(f"  {len(lines[name]):>4}  {name}: " + " ".join(k + (f"x{c}" if c > 1 else "") for k, c in nums[name].most_common(9)))
    return 0


def bits(args):
    """The report of bits_uses: without ARGS a table by struct and member, else each bit of the members named."""
    if args[:1] == ["left"]:
        return bits_left(" ".join(args[1:]))
    if args[:1] in (["write"], ["count"]):
        named, bare, left = bits_write(args[1:], args[0] == "count")
        print(f"canon bits: {named} uses named, {bare} still with a number")
        for what, n in left.most_common(40):
            print(f"  {n:>4}  {what}")
        return 0
    uses = bits_uses(args or None)
    if not args:
        count = collections.Counter()
        for _f, _n, _fn, owner, member, ops in uses:
            if any(o[0] in ("&", "|", "^", "&=", "|=", "^=") and bits_value(o[3])[1] and bits_value(o[3])[0] not in
                   (0xFF, 0xFFFF, 0) for o in ops):
                count[owner, member] += 1
        print(f"canon bits: {sum(count.values())} uses of {len(count)} members with a bare number")
        for (owner, member), n in count.most_common(60):
            print(f"  {n:>5}  {owner}.{member}")
        return 0
    rows = collections.defaultdict(lambda: collections.defaultdict(lambda: collections.defaultdict(list)))
    masks = collections.defaultdict(lambda: collections.defaultdict(list))
    for f, n, fn, owner, member, ops in uses:
        for i, (op, _a, _b, con) in enumerate(ops):
            v, bare = bits_value(con)
            if v is None or not bare:
                continue
            what = {"&=": "clear", "|=": "set", "|": "set", "^=": "flip", "^": "flip", "=": "write", "&": "test",
                    "==": "equal", "!=": "equal"}.get(op, "shift")
            full = (1 << bits_width(owner, member)) - 1
            if op in ("&", "&=") and ("~" in con or bin(~v & full).count("1") < bin(v & full).count("1")):
                what, v = "clear", ~v & full
            where = f"{fn} ({f}:{n})"
            if what == "shift" or v == 0:
                masks[owner, member][what, f"{op} {con}"].append(where)
                continue
            if bin(v).count("1") > 1:
                masks[owner, member][what, f"{v:#x}"].append(where)
            for b in range(32):
                if v >> b & 1:
                    rows[owner, member][1 << b][what].append(where + ("" if v == 1 << b else f" with {v:#x}"))
    for key in sorted(rows, key=lambda k: -sum(len(w) for b in rows[k].values() for w in b.values())):
        print(f"== {key[0]}.{key[1]}")
        for b in sorted(rows[key]):
            total = " ".join(f"{w} {len(x)}" for w, x in sorted(rows[key][b].items()))
            print(f"  {b:#010x}  {total}")
            for w, x in sorted(rows[key][b].items()):
                print(f"      {w}: " + "; ".join(x))
        for (w, v), x in sorted(masks[key].items()):
            print(f"  mask {w} {v} x{len(x)}: " + "; ".join(x[:12]) + (" ..." if len(x) > 12 else ""))
    return 0


def include_text():
    """Every header in include/, one text (base_type's externs, macros and prototypes)."""
    text = ""
    for h in sorted(os.listdir(os.path.join(ROOT, "include"))):
        if h.endswith(".h"):
            with open(os.path.join(ROOT, "include", h), encoding="utf-8", errors="replace") as f:
                text += f.read() + "\n"
    return text


def base_type(lines, n, pos, types, cache):
    """The type in TYPES of the expression that ends right before LINES[n - 1][pos] (an `->` or `.`), when it is
    readable: a `((TYPE *) x)` cast, or a name (array elements included) declared as a local or
    parameter of the enclosing function, at file level or extern in include/, or a member of a struct whose own
    base is readable (a chain). None when not. TYPES None: any type (a chain's inner links)."""
    return base_type_of(lines, n, lines[n - 1][:pos], types, cache)


def base_type_of(lines, n, s, types, cache):
    """base_type on the expression S, the text of line N before the `->` or `.`."""
    def ok(t):
        return t is not None and (t in types if types is not None else t not in C_KEYWORDS)
    s = s.rstrip()
    while s.endswith("]"):  # an array element: its array
        depth, k = 0, len(s) - 1
        while k >= 0:
            depth += {"]": 1, "[": -1}.get(s[k], 0)
            if depth == 0:
                break
            k -= 1
        s = s[:k].rstrip()
    if s.endswith(")"):
        depth, k = 0, len(s) - 1
        while k >= 0:
            depth += {")": 1, "(": -1}.get(s[k], 0)
            if depth == 0:
                break
            k -= 1
        m = re.match(r"\(\s*\(\s*(?:struct\s+|union\s+)?(\w+)\s*\*\s*\)", s[k:])
        if m:
            return m.group(1) if ok(m.group(1)) else None
        call = re.search(r"(\w+)\s*$", s[:k])  # a call: a macro that casts, or a function's return type
        if not call or call.group(1) in C_KEYWORDS:  # no call: parentheses round the base, read through them
            inner = re.sub(r"(\+\+|--)\s*$", "", s[k + 1:-1].strip()).rstrip()
            return base_type_of(lines, n, inner, types, cache) if inner else None
        if "include" not in cache:
            cache["include"] = include_text()
        both = cache["include"] + "\n" + "\n".join(lines)
        d = re.search(r"#\s*define\s+" + call.group(1) + r"\([^)]*\)\s*\(\s*\(\s*(?:struct\s+|union\s+)?(\w+)\s*\*\s*\)",
                      both) or \
            re.search(r"^(?:extern\s+|static\s+)?(?:struct\s+|union\s+)?(\w+)\s*\*+\s*" + call.group(1) + r"\s*\(", both, re.M)
        return d.group(1) if d and ok(d.group(1)) else None
    m = re.search(r"(\w+)$", s)
    if not m:
        return None
    name = m.group(1)
    before = s[:m.start()].rstrip()
    if before.endswith(("->", ".")):  # a member: its struct's declared type for it, else its unique type
        outer = base_type_of(lines, n, before[:-2] if before.endswith("->") else before[:-1], None, cache)
        if outer is not None:
            if "decls" not in cache:
                cache["decls"] = member_decls("\n".join(lines))
            mem = cache["decls"].get(outer, {})
            key = name if name in mem else cache.get("olds", {}).get(name, {}).get(outer)  # an old name too
            if key in mem:
                t = mem[key]
                return t if ok(t) else None
        if "members" not in cache:
            cache["members"] = member_types()
        t = cache["members"].get(name, set())
        return next(iter(t)) if len(t) == 1 and ok(next(iter(t))) else None
    decl = re.compile(r"(?:^\s*|[;{(,]\s*)(?:(?:extern|static|register|const|volatile)\s+)*(?:struct\s+|union\s+)?"
                      r"(\w+)\s*(?:[^;(){}=,]*?[\s*])?\**\s*" + re.escape(name) + r"\s*(?:\[[^\]]*\]\s*)*[;,=)\[]",
                      re.M)
    k = n - 1
    while k >= 0:  # the function: back to its head (a line at column 0 that is not a brace or a directive)
        for t in decl.findall(lines[k]):
            if ok(t):
                return t
            if t not in ("return", "else", "case", "goto", "sizeof") and re.match(r"[A-Za-z_]", t) \
                    and re.search(r"\b" + re.escape(t) + r"\b\s*\**\s*" + re.escape(name) + r"\b", lines[k]):
                return None  # declared, but as another type
        if k < n - 1 and re.match(r"[A-Za-z_]", lines[k]) and "(" in lines[k]:
            break
        k -= 1
    if "file" not in cache:  # file level: lines at column 0 only (another function's local is no answer), and no
        # function head or prototype (another function's parameter is no answer either)
        cache["file"] = "\n".join(l for l in lines if l[:1] not in (" ", "\t") and "(" not in l)
    for t in decl.findall(cache["file"]):
        if ok(t):
            return t
    if "include" not in cache:
        cache["include"] = include_text()
    m = re.search(r"\bextern\s+(?:(?:const|volatile)\s+)*(?:struct\s+|union\s+)?(\w+)\s*\**\s*" + re.escape(name) +
                  r"\s*[\[;]", cache["include"]) or \
        re.search(r"^[ \t]*#[ \t]*define[ \t]+" + re.escape(name) + r"[ \t]+\(\s*\(\s*(?:struct\s+|union\s+)?(\w+)\s*\*\s*\)",
                  "\n".join(lines) + "\n" + cache["include"], re.M)  # a macro that casts
    return m.group(1) if m and ok(m.group(1)) else None


def fields_batch(paths, dry=False):
    """Many structs' members named in one run: FILES as fields_read_batch reads them. DRY: the
    refusals only."""
    rc, dirty, err = run(["git", "-C", ROOT, "status", "--porcelain", "--untracked-files=no", "--", "src", "include"])
    if not dry and (rc or dirty.strip()):  # settle starts lines again from HEAD's text
        print(f"canon fields batch: commit src/ and include/ first ({len(dirty.splitlines())} files changed) {err.strip()}")
        return 2
    sects = fields_read_batch(paths)
    multi = {}  # OLD -> {struct: NEW}
    for header, struct_name, pairs in sects:
        for old, new in pairs:
            multi.setdefault(old, {})[struct_name] = new
    refused = []
    preps = {}
    danger = {}  # OLD -> the NEWs another batch struct also holds: never a pick for an unread type
    outside = {}  # OLD -> the NEWs a struct outside the batch holds with OLD: never a pick for an unread type in company
    for header, struct_name, pairs in sects:
        prep = fields_prepare(header, struct_name, pairs, multi, lenient=True)
        if isinstance(prep, str):
            refused.append(f"{struct_name}: {prep}")
        elif prep[1]:
            refused.append(f"{struct_name}: already named (a batch is a first run)")
        else:
            preps[struct_name] = prep[0]
            for s, o, n in fields_both(pairs, struct_name):
                if s not in multi.get(o, {}):
                    outside.setdefault(o, set()).add(n)
    for header, t, pairs in sects:
        if t not in preps:
            continue
        after = (preps[t] - {o for o, _ in pairs}) | {n for _, n in pairs}
        for old, new in pairs:
            for s, n in multi[old].items():
                if s != t and n != new and n in after:
                    danger.setdefault(old, set()).add(n)
    if danger or outside:
        print(f"canon fields batch: {sum(len(v) for v in danger.values())} NEWs another batch struct also holds "
              "(taken only where the base's type is read), "
              f"{sum(len(v) for v in outside.values())} a struct outside the batch holds with their OLD "
              "(also where the OLD is alone on its line)")
    if refused:
        print("canon fields batch: refused:")
        for r in refused:
            print("  " + r)
        return 2
    if dry:
        print(f"canon fields batch: {len(sects)} structs, {sum(len(p) for _, _, p in sects)} members: no refusal")
        return 0
    owners = fields_members(local=True)
    for header, struct_name, pairs in sects:
        fields_header(header, struct_name, dict(pairs), False)
    types = {s for _, s, _ in sects}
    log = os.path.join(ROOT, "build", "canon_fields.log")
    left = []
    for rnd in range(1, 7):
        nonmatching(log)
        where = {}
        with open(log, encoding="utf-8", errors="replace") as f:
            for line in f:
                m = re.match(r"(?:\S+: cc1: )?(.+?\.c(?:pp)?):(\d+): (?:structure|union|`[^']*') has no member named `(\w+)'",
                             line.strip())
                if m and m.group(3) in multi:
                    where.setdefault(m.group(1), {}).setdefault(int(m.group(2)), set()).add(m.group(3))
        left = sorted({o for lines in where.values() for olds in lines.values() for o in olds})
        print(f"canon fields batch: round {rnd}: {len(left)} old names still used on "
              f"{sum(len(v) for v in where.values())} lines")
        if not left:
            break
        renamed = typed = 0
        for cfile, lines in where.items():
            with open(cfile, encoding="utf-8") as f:
                text = f.read().split("\n")
            cache = {"olds": multi}
            at = {}  # the line each OLD stands on: cc1 names a statement's last line
            for n, olds in lines.items():
                for old in olds:
                    k = n
                    while not re.search(r"(?:->|\.)" + old + r"\b", text[k - 1]):
                        if k == 1 or n - k > 12 or re.search(r"[;{}]\s*(?:/\*.*)?$", text[k - 2]):
                            k = n
                            break
                        k -= 1
                    at.setdefault(k, set()).add(old)
            for n, olds in at.items():
                occ = [m for m in re.finditer(r"(->|\.)(\w+)\b", text[n - 1]) if m.group(2) in olds]
                for m in reversed(occ):
                    cands = multi[m.group(2)]
                    alone = sum(1 for x in occ if x.group(2) == m.group(2)) == 1
                    new = None
                    if len(cands) == 1 and alone:  # one struct renames OLD, and the line's error is this use's
                        new = next(iter(cands.values()))
                    else:
                        t = base_type(text, n, m.start(1), types, cache)
                        if t is not None:  # read: its NEW, or none (not a struct renaming OLD)
                            new = cands.get(t)
                            typed += new is not None
                        elif len(cands) == 1:  # unread, in company: not a NEW an outside struct holds
                            one = next(iter(cands.values()))
                            new = one if one not in outside.get(m.group(2), set()) else None
                    if new:
                        text[n - 1] = text[n - 1][:m.start(2)] + new + text[n - 1][m.end(2):]
                        renamed += 1
            with open(cfile, "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(text))
        print(f"canon fields batch: {renamed} uses renamed ({typed} by their declared type)")
        if not renamed and not fields_macros(where, multi, outside):
            break
    fields_settle([p for _, _, pairs in sects for p in pairs], log, multi=multi, danger=danger)
    for header, struct_name, pairs in sects:
        fields_after(struct_name, dict(pairs), owners)
    failed = nonmatching(log)  # after settle, which changes lines too
    with open(log, encoding="utf-8", errors="replace") as f:
        left = sorted({(os.path.basename(m.group(1)), m.group(2)) for m in
                       re.finditer(r"(\S+\.[ch]):\d+: .*has no member named `(\w+)'", f.read())})
    if left:
        print("canon fields batch: still not compiling: " + " ".join(f"{p}:{o}" for p, o in left) + f" (read {log})")
    return failed


def fields_macros(where, multi, outside):
    """An OLD the compiler names on a line that does not hold it stands in a #define's body.
    WHERE is {src file: {line: OLDs}}. The macros named on the line, and those their bodies name, are read from the
    file and include/; a body's ->OLD or .OLD becomes its NEW when one struct gives OLD and none outside the batch
    holds that NEW, else the macro is named for the hand. How many were renamed."""
    head = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\\\n|[^\n])*", re.M)
    heads = [os.path.join(ROOT, "include", n) for n in sorted(os.listdir(os.path.join(ROOT, "include")))
             if n.endswith(".h")]
    done, said = 0, set()
    for cfile, lines in where.items():
        texts = {}
        for p in [cfile] + heads:
            with open(p, encoding="utf-8") as f:
                texts[p] = f.read()
        macros = {}
        for p, t in texts.items():
            for m in head.finditer(t):
                macros.setdefault(m.group(1), (p, m.group(0)))
        source, todo = texts[cfile].split("\n"), {}
        for n, olds in lines.items():
            seen, queue = set(), re.findall(r"\w+", source[n - 1])
            while queue:
                w = queue.pop()
                if w in macros and w not in seen:
                    seen.add(w)
                    queue += re.findall(r"\w+", macros[w][1])
            for old in olds:
                if re.search(r"(?:->|\.)" + old + r"\b", source[n - 1]):
                    continue
                for w in seen:
                    if re.search(r"(?:->|\.)" + old + r"\b", macros[w][1]):
                        todo.setdefault(w, set()).add(old)
        for w, olds in sorted(todo.items()):
            path, body = macros[w]
            new_body = body
            for old in sorted(olds):
                news = sorted(set(multi[old].values()))
                if len(news) == 1 and news[0] not in outside.get(old, set()):
                    new_body = re.sub(r"(->|\.)" + old + r"\b", r"\g<1>" + news[0], new_body)
                elif (w, old) not in said:
                    said.add((w, old))
                    print(f"canon fields batch: by hand: #define {w} ({os.path.relpath(path, ROOT)}) holds {old}: "
                          + ", ".join(f"{s} {n}" for s, n in sorted(multi[old].items())))
            if new_body != body:
                texts[path] = texts[path].replace(body, new_body, 1)
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(texts[path])
                print(f"canon fields batch: #define {w} ({os.path.relpath(path, ROOT)}): {' '.join(sorted(olds))} renamed")
                done += 1
    return done


def fields_layout(text, start, end):
    """STRUCT's members between fields_span's START and END: [(offset, decl, name)], DECL the
    declaration with the name as @ and no spaces around `*`; a nested block is one member, at its opening line's
    offset, its whole text as the declaration (its own members' names included). None when a member has no
    `/* 0xNN */` offset comment (fields merge refuses it)."""
    out, depth, block, off = [], 0, [], None
    for k in range(start + 1, end):
        code = re.sub(r"/\*.*?\*/|//.*", "", text[k]).strip()
        if not code:
            continue
        m = re.match(r"\s*/\*\s*0x([0-9A-Fa-f]+)\s*\*/", text[k])
        if depth == 0 and not m:
            return None
        if depth == 0:
            off, block = int(m.group(1), 16), []
        block.append(code)
        depth += code.count("{") - code.count("}")
        if depth:
            continue
        code = " ".join(block)
        d = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$", code) if "{" in code else \
            re.search(r"\(\s*\*\s*(\w+)\s*\)", code) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$", code)
        if not d:
            return None
        name = d.group(1)
        decl = code[:d.start(1)] + "@" + code[d.end(1):]
        out.append((off, re.sub(r"\s*\*\s*", "*", " ".join(decl.split())), name))
    return out


def fields_merge(header, old, new, dry=False):
    """OLD, a second view of NEW, folded into NEW."""
    header = os.path.normpath(os.path.join(ROOT, header))
    texts = {}
    for d in ("include", "src"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if n.endswith((".c", ".cpp", ".h")):
                with open(os.path.join(ROOT, d, n), encoding="utf-8") as f:
                    texts[os.path.normpath(os.path.join(ROOT, d, n))] = f.read()
    lines = texts[header].split("\n")
    os_, oe = fields_span(lines, old)
    where = [(p, fields_span(t.split("\n"), new)) for p, t in texts.items() if p.endswith(".h")]
    where = [(p, s, e) for p, (s, e) in where if s is not None]
    if os_ is None or len(where) != 1:
        print(f"canon fields merge: refused: {old} in {header}: {os_ is not None}; {new} defined {len(where)} times")
        return 2
    nh, ns, ne = where[0]
    olds, news = fields_layout(lines, os_, oe), fields_layout(texts[nh].split("\n"), ns, ne)
    if olds is None or news is None:
        print(f"canon fields merge: refused: a member with no offset comment in {old if olds is None else new}")
        return 2
    at = {off: (decl, name) for off, decl, name in news}
    pairs, bad = [], []
    for off, decl, name in olds:
        if re.fullmatch(r"pad\w*", name):
            continue
        if at.get(off, ("",))[0] != decl:
            bad.append(f"0x{off:X} {decl.replace('@', name)} / {at[off][0].replace('@', at[off][1]) if off in at else '-'}")
        elif at[off][1] != name:
            pairs.append((name, at[off][1]))
    sizes = [re.search(r"size\s*=\s*(0x[0-9A-Fa-f]+)", t[e]) for t, e in ((lines, oe), (texts[nh].split("\n"), ne))]
    print(f"canon fields merge: {old} ({sizes[0].group(1) if sizes[0] else '?'}) into {new} "
          f"({sizes[1].group(1) if sizes[1] else '?'}): {len(olds)} members, {len(pairs)} to rename"
          + "".join(f"\n  {o} {n}" for o, n in pairs))
    if bad:
        print("canon fields merge: refused: no member of the same declaration at:" + "".join(f"\n  {b}" for b in bad))
        return 2
    if dry:
        return 0
    if pairs:
        path = os.path.join(ROOT, "build", "canon_merge.txt")
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(f"## {os.path.relpath(header, ROOT).replace(os.sep, '/')} {old}\n"
                    + "".join(f"{o} {n}\n" for o, n in pairs))
        rc = fields_batch([path])
        if rc:
            print("canon fields merge: the member renames left uses: nothing merged further")
            return rc
    with open(header, encoding="utf-8") as f:
        lines = f.read().split("\n")
    os_, oe = fields_span(lines, old)
    top = os_  # the comment block right above the definition goes with it
    if top > 0 and lines[top - 1].strip().endswith("*/"):
        k = top - 1
        while k > 0 and "/*" not in lines[k]:
            k -= 1
        if lines[k].lstrip().startswith("/*"):
            top = k
    while top > 0 and lines[top - 1].lstrip().startswith("//"):
        top -= 1
    gone = lines[top:oe + 1]
    print(f"canon fields merge: {old}'s definition and the comment above it went ({len(gone)} lines):"
          + "".join(f"\n  | {l}" for l in gone[:os_ - top]))
    with open(header, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines[:top] + lines[oe + 1:]))
    pat = re.compile(r"\b" + old + r"\b")
    fwd = re.compile(r"^[ \t]*typedef\s+(?:struct|union)\s+" + old + r"\s+" + old + r"\s*;[^\n]*\n", re.M)
    files = words = 0
    for d in ("include", "src"):
        for n in sorted(os.listdir(os.path.join(ROOT, d))):
            if not n.endswith((".c", ".cpp", ".h")):
                continue
            p = os.path.join(ROOT, d, n)
            with open(p, encoding="utf-8") as f:
                text = f.read()
            out, k = pat.subn(new, fwd.sub("", text))
            if out != text:
                with open(p, "w", encoding="utf-8", newline="\n") as f:
                    f.write(out)
                files, words = files + 1, words + k
    print(f"canon fields merge: {words} uses of {old} became {new} in {files} files")
    if re.search(r"typedef (struct|union) \{", texts[nh].split("\n")[ns]) and \
            any(re.search(r"\b(struct|union)\s+(" + old + "|" + new + r")\b", t) for t in texts.values()):
        print(f"canon fields merge: {new} has no tag: a `struct {new}` now in the text does not compile")
    log = os.path.join(ROOT, "build", "canon_fields.log")
    nonmatching(log)
    return 0


# --- setup: a fresh clone made buildable ---------------------------------------------------
# Each tool at a pinned version into the repository's vendor/ (git-ignored): a download is checked
# by its sha256, a source by its commit. No git may ask for input (a wrong name would open a
# sign-in window).
SN64_RELEASE = "https://github.com/marijnvdwerf/sn64/releases/download/1%2C0%2C0%2C2/"
SN64_FILES = {"cc1n64.exe": "d90df1028c46d826e37146dbcc3e3385f78c59e05a9ddd952daa94c9ad379d9c",
              "cppn64.exe": "277f1db571ab963df68a07af8b128995493208776dd68a69979809e45d912595",
              "asn64.exe": "53e3a9f8b7b9a06c8f5a781f01074441df3469e6bbe2df5438ba4e2d8fcf3819",
              "cc1pln64.exe": "85e3e9fa05640af67115279a992a616a1a1fec8cf56b2e58191196fbbc51853a"}
# libdragon's prerelease is replaced in place: its sha256 is the pin
BINUTILS_ZIP = ("https://github.com/DragonMinded/libdragon/releases/download/toolchain-continuous-prerelease/"
                "gcc-toolchain-mips64-win64.zip", "bd201c35afee4aceb9d2a80c6dc9d25eb2a4d426b1b26ef38e33881641b4d1d0")
KMC_GCC = ("https://github.com/decompals/mips-gcc-2.7.2.git", "43d1cdb67ed135879869b5266f01efaaada5e35a")
KMC_GAS = ("https://github.com/decompals/mips-binutils-2.6.git", "54514ded39ceb32165a125ddba04ca5b551773a2")
KMC_PATCH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "patches", "kmc-gcc-2.7.2-msys2.patch")
LIBGCC_GCC = ("https://github.com/pmret/gcc-papermario.git", "d97824ffc7517675646960442b3f512a473e4404")
LIBGCC_PATCH = os.path.join(os.path.dirname(KMC_PATCH), "gcc-2.8.1-before-1997-07-11.patch")
GAS_281 = ("https://ftp.gnu.org/gnu/binutils/binutils-2.8.1.tar.gz",
           "c7ad94c18f098f0580d0a7cd68638e98aa98571078536934fdc85f5e9047bf5a")
MSYS2 = ("C:/devkitPro/msys2/usr/bin", "C:/msys64/usr/bin")
NO_PROMPT = {"GIT_TERMINAL_PROMPT": "0", "GCM_INTERACTIVE": "never"}
LF = ("-c", "core.autocrlf=false", "-c", "core.eol=lf")
# decompals' own CI flags for a Darwin host, plus what MSYS2's gcc 15 needs
KMC_CFLAGS = ("-DDARWIN -DHAVE_STRERROR -std=gnu89 -Wno-return-type -Wno-error -Wno-implicit-function-declaration "
              "-Wno-int-conversion -Wno-incompatible-pointer-types")
GAS_CFLAGS = ("-std=gnu89 -Wno-implicit-int -Wno-return-type -Wno-error -Wno-implicit-function-declaration "
              "-Wno-int-conversion -Wno-incompatible-pointer-types -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0")


def setup_run(cmd, cwd=None, data=None):
    """One setup step: it asks for no input and opens no window; exits with its output on failure."""
    r = subprocess.run(cmd, cwd=cwd, input=data, capture_output=True, creationflags=FLAGS,
                       env={**os.environ, **NO_PROMPT})
    if r.returncode:
        sys.exit(f"setup FAILED: {' '.join(cmd)}\n{(r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]}")
    return r


def git(*args, cwd=None, data=None):
    return setup_run(["git", "-c", "credential.helper=", *LF, *args], cwd=cwd, data=data)


def sha256_of(path):
    import hashlib
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def fetch(url, sha256, dest):
    """url into dest, checked against its pinned sha256 (kept when it already matches)."""
    import urllib.request
    if os.path.isfile(dest) and sha256_of(dest) == sha256:
        return dest
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    print(f"setup: downloading {url}", flush=True)
    with urllib.request.urlopen(url, timeout=300) as r, open(dest + ".part", "wb") as f:
        shutil.copyfileobj(r, f, 1 << 20)
    got = sha256_of(dest + ".part")
    if got != sha256:
        sys.exit(f"setup FAILED: {url}\n  sha256 {got}\n  pinned {sha256}")
    os.replace(dest + ".part", dest)
    return dest


def rmtree(path):
    def unlock(func, p, _):
        os.chmod(p, 0o700)
        func(p)
    if os.path.isdir(path):
        shutil.rmtree(path, onerror=unlock)


def checkout(source, dest):
    """One commit, fetched alone by its hash, with LF line ends (a configure script needs them)."""
    url, commit = source
    rmtree(dest)
    os.makedirs(dest)
    git("init", "-q", cwd=dest)
    git("fetch", "-q", "--depth", "1", url, commit, cwd=dest)
    git("checkout", "-q", "FETCH_HEAD", cwd=dest)


def pinned(dest, pin):
    p = os.path.join(dest, ".pin")
    return os.path.isfile(p) and open(p).read().strip() == pin


def mark(dest, pin):
    with open(os.path.join(dest, ".pin"), "w") as f:
        f.write(pin + "\n")


def msys2_bash(script, log):
    """script run by an MSYS2 bash (its gcc and make), at below-normal priority, output to log."""
    msys = os.environ.get("MSYS_RUNTIME") or next(
        (d for d in MSYS2 if all(os.path.isfile(os.path.join(d, t + ".exe")) for t in ("bash", "make", "gcc"))), None)
    if not msys:
        sys.exit("setup FAILED: KMC gcc 2.7.2 and its gas are built from source with MSYS2 (decompals publish "
                 "no Windows build). Install MSYS2 (https://www.msys2.org), run `pacman -S --needed make gcc` "
                 "in its shell, or set MSYS_RUNTIME to an MSYS2 usr/bin that has bash, make and gcc.")
    with open(log, "wb") as f:
        r = subprocess.run([os.path.join(msys, "bash.exe"), "-c", 'export PATH="/usr/bin:$PATH" && ' + script],
                           stdout=f, stderr=subprocess.STDOUT, creationflags=FLAGS, env={**os.environ, **NO_PROMPT})
    return r.returncode


def msys_path(p):
    p = os.path.abspath(p).replace("\\", "/")
    return f"/{p[0].lower()}{p[2:]}" if re.match(r"^[A-Za-z]:", p) else p


def setup_kmc_gcc(dest):
    """KMC GCC 2.7.2's cc1 (decompals' source, the sys_nerr patch, decompals' configure)."""
    pin = KMC_GCC[1] + " " + sha256_of(KMC_PATCH)
    if pinned(dest, pin) and os.path.isfile(os.path.join(dest, "cc1.exe")):
        return
    checkout(KMC_GCC, dest)
    with open(KMC_PATCH, "rb") as f:
        git("apply", "-", cwd=dest, data=f.read().replace(b"\r\n", b"\n"))
    print("setup: building KMC gcc 2.7.2's cc1 with MSYS2 (a few minutes)", flush=True)
    # the parsers and the gperf table are committed: make them newer than their sources, or make
    # runs a modern bison on them, which fails (decompals' CI touches c-parse.c for the same reason)
    script = (f'cd "{msys_path(dest)}" && touch -d 2000-01-01 c-parse.in *.y *.gperf && '
              "touch -d 2000-01-02 c-parse.c c-parse.h cexp.c bi-parser.c bi-parser.h objc-parse.c c-gperf.h && "
              "./configure --target=mips-mips-gnu --prefix=/opt/cross --with-gnu-as --disable-gprof "
              "--disable-gdb --disable-werror --host=i386-pc-linux --build=i386-pc-linux && "
              f'make CFLAGS="{KMC_CFLAGS}" cc1')
    log = dest + ".log"
    if msys2_bash(script, log) or not os.path.isfile(os.path.join(dest, "cc1.exe")):
        with open(log, encoding="utf-8", errors="replace") as f:
            sys.exit(f"setup FAILED: building KMC gcc 2.7.2 (log: {log})\n{f.read()[-3000:]}")
    mark(dest, pin)


def setup_kmc_gas(dest):
    """KMC's gas 2.6 (decompals' source and configure), as gas/as-kmc.exe."""
    if pinned(dest, KMC_GAS[1]) and os.path.isfile(os.path.join(dest, "gas", "as-kmc.exe")):
        return
    checkout(KMC_GAS, dest)
    print("setup: building KMC's gas 2.6 with MSYS2", flush=True)
    script = (f'cd "{msys_path(dest)}" && ./configure --target=mips-kmc-elf --prefix=/opt/cross '
              "--disable-gprof --disable-gdb --disable-werror --host=i386-pc-linux --build=i386-pc-linux && "
              # libiberty's strsignal.c declares sys_siglist with other types than MSYS2's signal.h
              # ("conflicting types for 'sys_siglist'"); strict C89 hides signal.h's, and NSIG with
              # it, which is given back as cygwin/signal.h defines it (NSIG _NSIG)
              + " && ".join(f'make -C {d} CFLAGS="'
                            + (GAS_CFLAGS.replace("gnu89", "c89") + " -DNSIG=_NSIG" if d == "libiberty" else GAS_CFLAGS) + '"'
                            for d in ("bfd", "opcodes", "libiberty", "gas")))
    log = dest + ".log"
    msys2_bash(script, log)
    asnew = os.path.join(dest, "gas", "as.new")
    if not os.path.isfile(asnew):
        asnew += ".exe"
    if not os.path.isfile(asnew):
        with open(log, encoding="utf-8", errors="replace") as f:
            sys.exit(f"setup FAILED: building KMC's gas 2.6 (log: {log})\n{f.read()[-3000:]}")
    shutil.copyfile(asnew, os.path.join(dest, "gas", "as-kmc.exe"))
    mark(dest, KMC_GAS[1])


def setup_libgcc_gcc(dest, source=LIBGCC_GCC):
    """The cc1 of the game's libgcc: GCC 2.8.1 (Paper Mario's tree) with the patch, by its own configure."""
    pin = LIBGCC_GCC[1] + " " + sha256_of(LIBGCC_PATCH)
    if pinned(dest, pin) and os.path.isfile(os.path.join(dest, "cc1.exe")):
        return
    checkout(source, dest)
    with open(LIBGCC_PATCH, "rb") as f:
        git("apply", "-", cwd=dest, data=f.read().replace(b"\r\n", b"\n"))
    print("setup: building libgcc's cc1 with MSYS2 (a few minutes)", flush=True)
    script = (f'cd "{msys_path(dest)}" && touch -d 2000-01-01 configure.in c-parse.in *.y *.gperf && '
              "touch -d 2000-01-02 configure c-parse.c c-parse.h cexp.c bi-parser.c bi-parser.h c-gperf.h && "
              'CC="gcc -std=gnu89 -Wno-implicit-int -Wno-implicit-function-declaration -Wno-error" '
              "./configure --target=mips-nintendo-nu64 --prefix=/opt/cross --with-gnu-as --disable-gprof "
              "--disable-gdb --disable-werror --host=i386-pc-linux --build=i386-pc-linux && "
              f'make -j3 CFLAGS="{KMC_CFLAGS}" cc1')
    log = dest + ".log"
    if msys2_bash(script, log) or not os.path.isfile(os.path.join(dest, "cc1.exe")):
        with open(log, encoding="utf-8", errors="replace") as f:
            sys.exit(f"setup FAILED: building libgcc's cc1 (log: {log})\n{f.read()[-3000:]}")
    mark(dest, pin)


def setup_gas_281(dest, dl):
    """GNU binutils 2.8.1's gas, as gas/as-281.exe."""
    if pinned(dest, GAS_281[1]) and os.path.isfile(os.path.join(dest, "gas", "as-281.exe")):
        return
    import tarfile
    tgz = fetch(GAS_281[0], GAS_281[1], os.path.join(dl, GAS_281[0].rsplit("/", 1)[1]))
    rmtree(dest)
    top = os.path.dirname(dest)
    with tarfile.open(tgz) as f:
        f.extractall(top, filter="data")  # the archive's one folder is binutils-2.8.1, dest's own name
    print("setup: building gas 2.8.1 with MSYS2", flush=True)
    script = (f'cd "{msys_path(dest)}" && CC="gcc -std=gnu89 -Wno-implicit-int -Wno-implicit-function-declaration '
              '-Wno-error" ./configure --target=mips-elf --prefix=/opt/cross '
              "--disable-gprof --disable-gdb --disable-werror --host=i386-pc-linux --build=i386-pc-linux && "
              + " && ".join(f'make -C {d} CFLAGS="'
                            + (GAS_CFLAGS.replace("gnu89", "c89") + " -DNSIG=_NSIG" if d == "libiberty" else GAS_CFLAGS) + '"'
                            for d in ("bfd", "opcodes", "libiberty", "gas")))
    log = dest + ".log"
    msys2_bash(script, log)
    asnew = next((p for p in (os.path.join(dest, "gas", "as.new"), os.path.join(dest, "gas", "as.new.exe"))
                  if os.path.isfile(p)), None)
    if not asnew:
        with open(log, encoding="utf-8", errors="replace") as f:
            sys.exit(f"setup FAILED: building gas 2.8.1 (log: {log})\n{f.read()[-3000:]}")
    shutil.copyfile(asnew, os.path.join(dest, "gas", "as-281.exe"))
    mark(dest, GAS_281[1])


def setup_packer(dest):
    """zlib 1.0.4's deflate as a library re2_rom.py can load: the game's files were packed with it (zlib_pack)."""
    zlib = os.path.join(ROOT, "lib", "zlib")
    pin = git("rev-parse", "HEAD", cwd=zlib).stdout.decode().strip()
    if pinned(dest, pin):
        return
    os.makedirs(dest, exist_ok=True)
    out, log = os.path.join(dest, "zlib104.dll"), os.path.join(dest, "build.log")
    # no start-up code and Windows' own C library, so that it loads outside MSYS2
    script = (f'cd "{msys_path(zlib)}" && gcc -O2 -w -std=gnu89 -shared -nostdlib -Wl,-e,0 -o "{msys_path(out)}" '
              'deflate.c trees.c adler32.c zutil.c "$(cygpath -S)/msvcrt.dll"')
    if msys2_bash(script, log) or not os.path.isfile(out):
        with open(log, encoding="utf-8", errors="replace") as f:
            sys.exit(f"setup FAILED: building zlib 1.0.4's deflate (log: {log})\n{f.read()[-3000:]}")
    mark(dest, pin)


def setup():
    """A fresh clone made buildable: lib/ultralib, then every toolchain into vendor/."""
    if not os.path.isdir(os.path.join(ROOT, ".git")) and not os.path.isfile(os.path.join(ROOT, ".git")):
        sys.exit("setup FAILED: not a git checkout")
    for name in ("ultralib", "zlib"):
        git("submodule", "update", "--init", "lib/" + name, cwd=ROOT)
        sub = os.path.join(ROOT, "lib", name)
        git("config", "core.autocrlf", "false", cwd=sub)
        if b"w/crlf" in git("ls-files", "--eol", cwd=sub).stdout:
            sys.exit(f"setup FAILED: lib/{name} is checked out with CRLF line ends; "
                     f"run `git submodule deinit -f lib/{name}` and setup again")
    print("setup: lib/ultralib and lib/zlib checked out (LF)", flush=True)
    vendor = os.path.join(ROOT, "vendor")
    dl = os.path.join(vendor, "downloads")
    for name, sha in SN64_FILES.items():
        got = fetch(SN64_RELEASE + name, sha, os.path.join(dl, name))
        os.makedirs(os.path.join(vendor, "sn64"), exist_ok=True)
        shutil.copyfile(got, os.path.join(vendor, "sn64", name))
    print("setup: SN64 (cc1n64, cppn64, asn64)", flush=True)
    mips64 = os.path.join(vendor, "mips64")
    if not pinned(mips64, BINUTILS_ZIP[1]):
        import zipfile
        z = fetch(BINUTILS_ZIP[0], BINUTILS_ZIP[1], os.path.join(dl, BINUTILS_ZIP[0].rsplit("/", 1)[1]))
        rmtree(mips64)
        with zipfile.ZipFile(z) as f:
            f.extractall(mips64)
        mark(mips64, BINUTILS_ZIP[1])
    print("setup: mips64 binutils (libdragon)", flush=True)
    if os.name == "nt":
        setup_kmc_gcc(os.path.join(vendor, "kmc-build"))
        setup_kmc_gas(os.path.join(vendor, "mips-binutils-2.6"))
        setup_libgcc_gcc(os.path.join(vendor, "gcc-libgcc"))
        setup_gas_281(os.path.join(vendor, "binutils-2.8.1"), dl)
        setup_packer(os.path.join(vendor, "zlib-1.0.4"))
    print("setup: KMC gcc 2.7.2 and gas 2.6; libgcc's gcc and gas 2.8.1; zlib 1.0.4's packer", flush=True)
    print(f"setup: done; toolchains in {vendor}")
    return 0


with open(os.path.join(ROOT, "re2.us.sha1")) as f_:
    ROM_SHA1 = f_.read().split()[0]  # Resident Evil 2 (USA), big-endian .z64


def rom(path, jobs):
    """ROM -> code.bin, splat, fixasm, assets, build, romcheck: 0 when all match."""
    import hashlib
    with open(path, "rb") as f:
        data = f.read()
    if hashlib.sha1(data).hexdigest() != ROM_SHA1:
        why = ("its bytes are in another order (.v64 or .n64): convert it to .z64" if data[:4] in (b"\x37\x80\x40\x12", b"\x40\x12\x37\x80")
               else "it is not an N64 ROM" if data[:4] != b"\x80\x37\x12\x40"
               else f"its header says {data[0x20:0x34].decode('ascii', 'replace').strip()}, region {chr(data[0x3E])}, version 1.{data[0x3F]}")
        sys.exit(f"canon rom: {path} is not Resident Evil 2 (USA, version 1.0) as a big-endian .z64: {why}. The sha1 must be {ROM_SHA1}")
    base = os.path.join(ROOT, "baserom.us.z64")
    if os.path.abspath(path) != os.path.abspath(base):
        shutil.copyfile(path, base)
    path = base
    tools = os.path.dirname(os.path.abspath(__file__))
    assets = os.path.join(ROOT, "build", "assets_re2")

    def step(name, cmd):
        print(f"canon rom: {name}", flush=True)
        # captured and printed: with no window the child's own stdout went nowhere (romcheck's verdict)
        r = subprocess.run(cmd, cwd=ROOT, creationflags=FLAGS, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        print(r.stdout.decode("utf-8", "replace").rstrip(), flush=True)
        if r.returncode:
            sys.exit(f"canon rom: {name} FAILED (exit {r.returncode})")
    # code.bin only: the yaml and symbol files are tracked (re2_rom.py splat needs IDA's exports)
    step("code.bin from the ROM", [sys.executable, os.path.join(tools, "re2_rom.py"), "codebin", path])
    shutil.rmtree(os.path.join(ROOT, "asm"), ignore_errors=True)  # splat leaves an earlier split's files behind
    step("splat", [sys.executable, "-m", "splat", "split", "re2.us.yaml"])
    files, lines = fixasm()
    print(f"canon rom: fixasm: {lines} lines in {files} files", flush=True)
    step("assets extracted", [sys.executable, os.path.join(tools, "re2_rom.py"), "extract", assets])
    print("canon rom: build", flush=True)
    if build(jobs):
        sys.exit("canon rom: build FAILED")
    step("romcheck", [sys.executable, os.path.join(tools, "re2_rom.py"), "romcheck", assets])
    return 0


def function_text(text, func):
    """FUNC's definition in a C file's text (its first line to its closing `}` at column 0), or None."""
    lines = text.split("\n")
    head = re.compile(r"^[A-Za-z_].*\b" + re.escape(func) + r"\s*\(")
    for i, l in enumerate(lines):
        if head.match(l) and not l.rstrip().endswith(";") and not l.startswith("INCLUDE_ASM"):
            for j in range(i + 1, len(lines)):
                if lines[j].rstrip() == "}":
                    return "\n".join(lines[i:j + 1])
    return None


def graft(text, func, definition):
    """text with FUNC's parked block (#ifdef NON_MATCHING ... #else INCLUDE_ASM ... #endif) or its bare
    INCLUDE_ASM line replaced by definition; None when FUNC has no INCLUDE_ASM in text."""
    lines = text.split("\n")
    at = [k for k, l in enumerate(lines) if l.startswith("INCLUDE_ASM(") and re.search(r",\s*" + re.escape(func) + r"\s*\)", l)]
    if not at:
        return None
    k = at[0]
    lo, hi = k, k
    if k >= 1 and k + 1 < len(lines) and lines[k - 1].strip() == "#else" and lines[k + 1].strip() == "#endif":
        s = k - 2
        while s >= 0 and lines[s].strip() != "#ifdef NON_MATCHING":
            s -= 1
        if s >= 0:
            lo, hi = s, k + 1
    keep = []
    if lo < k:  # a note between #ifdef NON_MATCHING and the parked definition stays
        head = re.compile(r"^[A-Za-z_].*\b" + re.escape(func) + r"\s*\(")
        for l in lines[lo + 1:k]:
            if head.match(l) and not l.rstrip().endswith(";"):
                break
            keep.append(l)
    return "\n".join(lines[:lo] + keep + definition.split("\n") + lines[hi + 1:])


def replace_parked(text, func, definition):
    """text with FUNC's C under its #ifdef NON_MATCHING (before #else INCLUDE_ASM) replaced by
    definition; None when FUNC is not parked in text."""
    lines = text.split("\n")
    at = [k for k, l in enumerate(lines) if l.startswith("INCLUDE_ASM(") and re.search(r",\s*" + re.escape(func) + r"\s*\)", l)]
    if not at or at[0] < 1 or lines[at[0] - 1].strip() != "#else":
        return None
    k = at[0]
    s = k - 2
    while s >= 0 and lines[s].strip() != "#ifdef NON_MATCHING":
        s -= 1
    if s < 0:
        return None
    block = "\n".join(lines[s + 1:k - 1])
    old = function_text(block, func)
    if old is None:
        return None
    return "\n".join(lines[:s + 1] + [block.replace(old, definition, 1)] + lines[k - 1:])


def new_externs(ctext, stext):
    """The one-line extern declarations in a copy's text that its src file's text lacks, as a block
    to go above a grafted function ("" when none)."""
    have = set(l.strip() for l in stext.split("\n"))
    ext = [l for l in ctext.split("\n") if l.startswith("extern ") and l.rstrip().endswith(";") and l.strip() not in have]
    return "\n".join(ext) + "\n\n" if ext else ""


def copy_preamble(ctext, func, stext):
    """The lines a copy has between the #ifdef NON_MATCHING (or #if 0) above FUNC's definition and the
    definition (types, prototypes, helpers), less the m2c draft note and lines stext already has, as a
    block to go above a grafted function ("" when none)."""
    lines = ctext.split("\n")
    head = re.compile(r"^[A-Za-z_].*\b" + re.escape(func) + r"\s*\(")
    at = [k for k, l in enumerate(lines) if head.match(l) and not l.rstrip().endswith(";")]
    if not at:
        return ""
    k = at[0]
    s = k - 1
    while s >= 0 and lines[s].strip() not in ("#ifdef NON_MATCHING", "#if 0"):
        if lines[s].startswith("INCLUDE_ASM(") or lines[s].rstrip() == "}" or lines[s].strip() == "#endif":
            return ""
        s -= 1
    if s < 0:
        return ""
    have, parked = set(), False  # what src compiles: a parked block's C (#ifdef NON_MATCHING .. #else) is not
    slines = stext.split("\n")
    asm = [j for j, l in enumerate(slines) if l.startswith("INCLUDE_ASM(") and re.search(r",\s*" + re.escape(func) + r"\s*\)", l)]
    for l in slines[:asm[0] if asm else len(slines)]:  # declared above the function, not below it
        if l.strip() == "#ifdef NON_MATCHING":
            parked = True
        elif parked and l.strip() in ("#else", "#endif"):
            parked = False
        elif not parked:
            have.add(l.strip())
    # only whole one-line declarations are dropped as already there; a struct body's lines stay
    out = [l for l in lines[s + 1:k] if not l.startswith("/* m2c draft (canon seeds")
           and not ((l.startswith("#include") or (l[:1].isalpha() and l.rstrip().endswith(";"))) and l.strip() in have)]
    # a struct src (above the function) or a header already defines is dropped, body and all
    defined = "\n".join(have)
    for n in os.listdir(os.path.join(ROOT, "include")):
        if n.endswith(".h"):
            with open(os.path.join(ROOT, "include", n), encoding="utf-8", errors="replace") as f:
                defined += "\n" + f.read()
    kept, skip = [], False
    for l in out:
        m = re.match(r"(?:typedef\s+)?struct\s+(\w+)\s*\{", l)
        if m and re.search(r"\bstruct\s+" + re.escape(m.group(1)) + r"\s*\{", defined):
            skip = True
        if not skip:
            kept.append(l)
        elif l.startswith("}") and l.rstrip().endswith(";"):
            skip = False
    out = kept
    while out and not out[0].strip():
        out.pop(0)
    while out and not out[-1].strip():
        out.pop()
    return "\n".join(out) + "\n\n" if out else ""


def without_if0(text):
    """text without its `#if 0` ... `#endif` blocks (a copy keeps a dead m2c draft there, and the
    first definition found must be the live one); nested #if inside them is followed. An `#else` or
    `#elif` of an `#if 0` holds live code, so such a block raises ValueError."""
    out, depth = [], 0
    for l in text.split("\n"):
        s = l.strip()
        if depth == 0 and re.match(r"#\s*if\s+0\s*(?:/[*/].*)?$", s):
            depth = 1
            continue
        if depth:
            if re.match(r"#\s*if", s):
                depth += 1
            elif re.match(r"#\s*endif\b", s):
                depth -= 1
            elif depth == 1 and re.match(r"#\s*(else|elif)\b", s):
                raise ValueError(f"an `#if 0` with `{s}`: its live branch is for the hand")
            continue
        out.append(l)
    return "\n".join(out)


def copy_block(ctext, func):
    """Everything between the #ifdef NON_MATCHING around FUNC's definition in a copy and its #else,
    less the m2c draft note; None when FUNC's definition is not in such a block."""
    lines = ctext.split("\n")
    head = re.compile(r"^[A-Za-z_].*\b" + re.escape(func) + r"\s*\(")
    at = [k for k, l in enumerate(lines) if head.match(l) and not l.rstrip().endswith(";")]
    if not at:
        return None
    s = at[0] - 1
    while s >= 0 and lines[s].strip() != "#ifdef NON_MATCHING":
        if lines[s].strip() in ("#else", "#endif"):
            return None
        s -= 1
    e = at[0] + 1
    while e < len(lines) and lines[e].strip() != "#else":
        if lines[e].strip() in ("#endif", "#ifdef NON_MATCHING"):
            return None
        e += 1
    if s < 0 or e >= len(lines):
        return None
    return "\n".join(l for l in lines[s + 1:e] if not l.startswith("/* m2c draft (canon seeds")).strip("\n")


def drop_declared_protos(block, func, stext=""):
    """block without its one-line function prototypes (column 0, ending `);`, m2c's `/* extern */`
    ones too) for functions other than FUNC that a header in include/ (or lib/ultralib's) declares,
    and without one-line `extern T name...;` lines for a name src (stext) or a header declares
    already (src's type stands; check refuses if the match needed the copy's)."""
    heads = ""
    for d in (os.path.join(ROOT, "include"), os.path.join(ROOT, "lib", "ultralib", "include", "PR")):
        if os.path.isdir(d):
            for n in os.listdir(d):
                if n.endswith(".h"):
                    with open(os.path.join(d, n), encoding="utf-8", errors="replace") as f:
                        heads += f.read() + "\n"
    out = []
    for l in block.split("\n"):
        m = re.match(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;{]*\)\s*;\s*(/\*.*\*/)?\s*$", l)
        if m and m.group(1) != func and not l.startswith(("extern ", "typedef")) \
                and re.search(r"\b" + re.escape(m.group(1)) + r"\s*\([^;{]*\)\s*;", heads):
            continue
        e = re.match(r"^extern\s+[\w\s\*]+?\**\b(\w+)\s*(\[[^\]]*\])*\s*;", l)
        if e and re.search(r"^extern\s[^;\n]*\b" + re.escape(e.group(1)) + r"\b\s*(\[[^\]]*\])*\s*;",
                           stext + "\n" + heads, re.M) and l.strip() not in stext:
            continue
        out.append(l)
    return "\n".join(out)


def park_bare(text, func, definition):
    """text with FUNC's bare INCLUDE_ASM line wrapped as a parked block holding definition; None when
    FUNC has no bare INCLUDE_ASM line."""
    lines = text.split("\n")
    at = [k for k, l in enumerate(lines) if l.startswith("INCLUDE_ASM(") and re.search(r",\s*" + re.escape(func) + r"\s*\)", l)]
    if not at or (at[0] >= 1 and lines[at[0] - 1].strip() == "#else"):
        return None
    k = at[0]
    return "\n".join(lines[:k] + ["#ifdef NON_MATCHING"] + definition.split("\n") + ["#else", lines[k], "#endif"] + lines[k + 1:])


def land_closer(run):
    """The "closer" results of permuter/runs/RUN/*.json (func, file, copy, status): each definition replaces the parked C
    when it checks nearer in src/ (a size difference ranks after any same-size count); then one full build."""
    import json
    rundir = os.path.join(ROOT, "permuter", "runs", run)
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)

    def rank(func, text):
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, n = check_source(func, with_prelude(text), sfile_of(func), work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        if status == "ERROR":
            return None, detail
        return (1 if detail.startswith("size") else 0, n), detail

    originals, kept, refused = {}, [], []
    for name in sorted(os.listdir(rundir)):
        if not name.endswith(".json"):
            continue
        with open(os.path.join(rundir, name), encoding="utf-8") as f:
            r = json.load(f)
        if r.get("status") != "closer":
            continue
        func, src, copy = r["func"], r["file"], r["copy"]
        try:
            with open(os.path.join(ROOT, copy), encoding="utf-8") as f:
                ctext = without_if0(f.read())
        except ValueError as e:
            refused.append(f"{func}: {e}")
            continue
        definition = function_text(ctext, func)
        spath = os.path.join(ROOT, src)
        with open(spath, encoding="utf-8") as f:
            stext = f.read()
        new = None
        if definition:
            for old, real in rename_pairs():
                definition = re.sub(r"\b" + re.escape(old) + r"\b", real, definition)
            pre = copy_preamble(ctext, func, stext)
            ext = new_externs(ctext, stext + "\n" + pre)
            # with the copy's helpers first, then without (a helper src's parked block already has)
            tries = [t for t in (replace_parked(stext, func, pre + ext + definition),
                                 replace_parked(stext, func, definition)) if t is not None]
            if not tries:  # a bare INCLUDE_ASM function (a seeded m2c draft): park its C
                tries = [t for t in (park_bare(stext, func, pre + ext + definition),
                                     park_bare(stext, func, definition)) if t is not None]
        else:
            tries = []
        if not tries:
            refused.append(f"{func}: no definition in the copy, or not parked in {src}")
            continue
        was, wd = rank(func, stext)
        now, nd, new = None, "", None
        for t in tries:
            r_, d_ = rank(func, t)
            if r_ is not None and (now is None or r_ < now):
                now, nd, new = r_, d_, t
            elif new is None:
                nd = d_
        if now is None or (was is not None and now >= was):
            refused.append(f"{func}: in src/ {nd}, the parked C {wd}")
            continue
        originals.setdefault(spath, stext)
        with open(spath, "w", encoding="utf-8", newline="\n") as f:
            f.write(new)
        kept.append(f"{func} ({wd} -> {nd})")
    for r in refused:
        print(f"canon land: closer refused {r}")
    if not kept:
        print(f"canon land: {run}: no closer copy kept")
        return 1
    if build(3) != 0:
        for p, t in originals.items():
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(t)
        print(f"canon land: {run}: the build failed; every closer put back")
        return 1
    print(f"canon land: {run}: {len(kept)} closer kept as parked C, the build MATCHES: " + ", ".join(kept))
    print("canon land: their notes may still give the old distance: edit them, then commit")
    return 0


def land(run):
    """The MATCH results of permuter/runs/RUN/*.json (func, file, copy, status) into src/: copy checked again, function
    grafted and checked in src/, then one full build. Returns 0 when the build matches with every graft kept."""
    import json
    rundir = os.path.join(ROOT, "permuter", "runs", run)
    if not os.path.isdir(rundir):
        print(f"canon land: no run {run} under permuter/runs/")
        return 1
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)

    def checked(func, text):
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            return check_source(func, with_prelude(text), sfile_of(func), work)[:2]
        finally:
            shutil.rmtree(work, ignore_errors=True)

    originals, landed, refused = {}, [], []
    for name in sorted(os.listdir(rundir)):
        if not name.endswith(".json"):
            continue
        with open(os.path.join(rundir, name), encoding="utf-8") as f:
            r = json.load(f)
        if r.get("status") != "MATCH":
            continue
        func, src, copy = r["func"], r["file"], r["copy"]
        try:
            with open(os.path.join(ROOT, copy), encoding="utf-8") as f:
                ctext = without_if0(f.read())
        except ValueError as e:
            refused.append(f"{func}: {e}")
            continue
        status, detail = checked(func, ctext)
        if status != "MATCH":
            refused.append(f"{func}: its copy checks {status} {detail}")
            continue
        definition = function_text(ctext, func)
        spath = os.path.join(ROOT, src)
        with open(spath, encoding="utf-8") as f:
            stext = f.read()
        pre = copy_preamble(ctext, func, stext)
        new = None
        if definition:
            block = pre + new_externs(ctext, stext + "\n" + pre) + definition
            for old, real in rename_pairs():
                block = re.sub(r"\b" + re.escape(old) + r"\b", real, block)
            block = drop_declared_protos(block, func, stext)
            new = graft(stext, func, block)
        if new is None:
            refused.append(f"{func}: no definition in the copy, or no INCLUDE_ASM left in {src}")
            continue
        status, detail = checked(func, new)
        whole = copy_block(ctext, func) if status != "MATCH" else None
        if whole:  # the copy's whole parked block, as it stood when its check matched
            for old, real in rename_pairs():
                whole = re.sub(r"\b" + re.escape(old) + r"\b", real, whole)
            alt = graft(stext, func, whole)
            if alt is not None:
                s2, d2 = checked(func, alt)
                if s2 == "MATCH":
                    new, status, detail = alt, s2, d2
        if status != "MATCH":
            refused.append(f"{func}: grafted into {src} it checks {status} {detail} (the copy's other "
                           f"edits, e.g. a new extern or field, are not grafted)")
            continue
        originals.setdefault(spath, stext)
        with open(spath, "w", encoding="utf-8", newline="\n") as f:
            f.write(new)
        landed.append(f"{func} ({src})")
    for r in refused:
        print(f"canon land: refused {r}")
    if not landed:
        print(f"canon land: {run}: nothing landed")
        return 1
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = build(3)
    print(buf.getvalue(), end="")
    while rc != 0:  # put back only the files the failure names, and build again (a link error is cut short)
        bad = set(re.findall(r"build/src/(\w+)\.o", buf.getvalue()))
        bad |= set(re.findall(r"^(\w+): cc1:", buf.getvalue(), re.M))
        back = [p for p in originals if stem_of(p) in bad]
        if not back or len(back) == len(originals):
            break
        for p in back:
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(originals.pop(p))
        names = set("src/" + os.path.basename(p) for p in back)
        for l in [l for l in landed if l.split("(")[-1].rstrip(")") in names]:
            landed.remove(l)
            print(f"canon land: put back {l}: its file fails the build")
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = build(3)
        print(buf.getvalue(), end="")
    if rc != 0:
        for p, t in originals.items():
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(t)
        print(f"canon land: {run}: the build failed with the grafts; every graft put back")
        return 1
    print(f"canon land: {run}: {len(landed)} landed, the build MATCHES: " + ", ".join(landed))
    print("canon land: their notes above them may still say Parked: edit them, then commit")
    return 0


def parked(out, skip_runs=()):
    """Every parked function in src/ (INCLUDE_ASM under the #else of an #ifdef NON_MATCHING), written to
    OUT as JSON [{file, func}]; those with a result in permuter/runs/<skip_runs>/ are left out."""
    import json
    tried = set()
    for run in skip_runs:
        d = os.path.join(ROOT, "permuter", "runs", run)
        tried |= {n[:-5] for n in os.listdir(d) if n.endswith(".json")} if os.path.isdir(d) else set()
    rows = []
    for name in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not name.endswith(C_EXT):
            continue
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            lines = f.read().split("\n")
        inside = False
        for k, l in enumerate(lines):
            s = l.strip()
            if s == "#ifdef NON_MATCHING":
                inside = True
            elif s == "#endif":
                inside = False
            elif inside and l.startswith("INCLUDE_ASM(") and k >= 1 and lines[k - 1].strip() == "#else":
                m = re.search(r",\s*(\w+)\s*\)", l)
                if m and m.group(1) not in tried:
                    rows.append({"file": "src/" + name, "func": m.group(1)})
    if os.environ.get("RE2_TODO"):
        with open(os.environ["RE2_TODO"], encoding="utf-8") as f:
            order = {l.split()[1]: k for k, l in enumerate(f)}
        skip = os.environ.get("RE2_SKIP", "").split()
        rows = sorted((r for r in rows if r["func"] not in skip), key=lambda r: order.get(r["func"], len(order)))
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        json.dump(rows, f, indent=1)
    print(f"canon parked: {len(rows)} parked functions in {len({r['file'] for r in rows})} files -> {out}")
    rounds, seen = [], {}
    for r in rows:
        n = seen.get(r["file"], 0)
        seen[r["file"]] = n + 1
        if n == len(rounds):
            rounds.append([])
        rounds[n].append(r)
    stem = out[:-5] if out.endswith(".json") else out
    for n, rnd in enumerate(rounds, 1):
        with open(f"{stem}-{n}.json", "w", encoding="utf-8", newline="\n") as f:
            json.dump(rnd, f, indent=1)
    print(f"canon parked: {len(rounds)} rounds of one function per file: "
          + ", ".join(f"{stem}-{n}.json ({len(r)})" for n, r in enumerate(rounds, 1)))
    return 0


def todo(out, jobs=3):
    """Every function still in asm, nearest first: OUT lines `file func bytes kind verdict distance`.
    kind is PARKED (its C under #ifdef NON_MATCHING, measured by check now) or BARE (m2c's verdict and
    distance from build/m2c/results.tsv, `-` for no draft)."""
    sizes = {}
    for d, p in all_function_files():
        info = function_info(p)
        if info:
            sizes[info[0]] = info[1]
    drafts = {}
    res = os.path.join(ROOT, "build", "m2c_typed", "results.tsv")
    if not os.path.exists(res):
        res = os.path.join(ROOT, "build", "m2c", "results.tsv")
    if os.path.exists(res):
        with open(res, encoding="utf-8") as f:
            for row in f:
                p = row.rstrip("\n").split("\t")
                if len(p) >= 2:
                    drafts[p[0]] = (p[1], p[2] if len(p) > 2 else "")
    rows, texts = [], {}
    for name in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not name.endswith(C_EXT):
            continue
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            texts[name] = f.read()
        stack = []
        for l in texts[name].split("\n"):
            s = l.strip()
            if s.startswith("#if"):
                stack.append("c" if s == "#ifdef NON_MATCHING" else "x")
            elif s.startswith("#else") and stack and stack[-1] == "c":
                stack[-1] = "asm"
            elif s.startswith("#endif") and stack:
                stack.pop()
            m = re.match(r'INCLUDE_ASM\("[^"]+", (\w+)\)', l)
            if m:
                rows.append([name, m.group(1), "PARKED" if "asm" in stack else "BARE"])

    def short(detail):
        m = re.match(r"(\d+) of (\d+) words", detail)
        if m:
            return f"{m.group(1)}/{m.group(2)}", int(m.group(1)) / int(m.group(2))
        m = re.match(r"size 0x([0-9A-F]+), the game's 0x([0-9A-F]+)", detail)
        if m:
            a, b = int(m.group(1), 16), int(m.group(2), 16)
            return f"size{(a - b) // 4:+d}", 1 + abs(a - b) / max(b, 1)
        return "-", 9

    def measure(r):
        name, func, kind = r
        size = sizes.get(func, 0)
        if kind == "BARE":
            status, detail = drafts.get(func, ("-", ""))
            dist, rank = short(detail)
            return (2, rank, size), f"src/{name} {func} {size} BARE {status} {dist}"
        os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, _ = check_source(func, with_prelude(texts[name]), sfile_of(func), work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        dist, rank = short(detail)
        return (0 if status == "MATCH" else 1, rank, size), f"src/{name} {func} {size} PARKED {status} {dist}"

    with ThreadPoolExecutor(jobs) as pool:
        done = sorted(pool.map(measure, rows))
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("".join(line + "\n" for _, line in done))
    for kind in ("PARKED", "BARE"):
        kept = [r for r in rows if r[2] == kind]
        print(f"canon todo: {len(kept)} {kind}, {sum(sizes.get(r[1], 0) for r in kept):,} bytes")
    print(f"canon todo: {sum(1 for k, _ in done if k[0] == 0)} parked functions MATCH as they stand -> {out}")
    return 0


def checkc(out, jobs=3):
    """Every function in C (splat's asm/matchings/<piece>/ for each src/<piece>.c) checked alone; OUT
    gets `file func verdict detail` for each that is not MATCH. The full build proves the bytes of the
    whole; this proves each function's C on its own, as check reads it."""
    rows, texts = [], {}
    for name in sorted(os.listdir(os.path.join(ROOT, "src"))):
        d = os.path.join(ROOT, "asm", "matchings", stem_of(name))
        if not name.endswith(C_EXT) or not os.path.isdir(d):
            continue
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            texts[name] = f.read()
        rows += [(name, s[:-2], os.path.join(d, s)) for s in sorted(os.listdir(d)) if s.endswith(".s")]

    def one(r):
        name, func, sfile = r
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, _ = check_source(func, with_prelude(texts[name]), sfile, work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        return name, func, status, detail

    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    with ThreadPoolExecutor(jobs) as pool:
        done = list(pool.map(one, rows))
    bad = [r for r in done if r[2] != "MATCH"]
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("".join(f"src/{n} {fn} {s} {d}\n" for n, fn, s, d in bad))
    print(f"canon checkc: {len(done)} functions in C, {len(done) - len(bad)} MATCH, {len(bad)} not -> {out}")
    return 0 if not bad else 1


WRAP_DECL = re.compile(r"^(?:(?:const|static|register|volatile|unsigned|signed|struct|union)\s+)*"
                       r"(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|int|char|short|long|void|float|double|[A-Z]\w*)\b"
                       r"[\s*]+\w+\s*(?:\[[^\]]*\]\s*)*(?:=.*)?;$")
WRAP_SKIP = ("return", "break", "continue", "goto", "case ", "default", "do ", "do{", "}", "else", "if ", "if(",
             "for ", "for(", "while", "#", "/*", "//", "*/")


def wraps(func, cfile, jobs=2, dead=None):
    """The loop-depth lever (gcc 2.8 flow.c: REG_N_REFS += loop_depth; sched.c: loop notes are a barrier; cse
    ends a block at a loop end), swept: each simple statement of FUNC in CFILE wrapped alone in
    `do { } while (0)`, an empty one before each, then every pair of the singles not worse than the base.
    Each variant is checked as check checks it; the ranking goes to build/wraps_<func>.txt.
    dead = (COND, BODY): instead, `if (COND) { BODY }` before each statement or block end, singles only."""
    mode = "dead" if dead else "wraps"
    with open(cfile, encoding="utf-8") as f:
        lines = f.read().split("\n")
    head = re.compile(r"^[A-Za-z_][^;]*\b" + re.escape(func) + r"\s*\(")
    start = next((i for i, ln in enumerate(lines) if head.match(ln) and not ln.rstrip().endswith(";")), None)
    if start is None:
        sys.exit(f"canon {mode}: no definition of {func} in {cfile}")
    end = next(i for i in range(start + 1, len(lines)) if lines[i] == "}")
    cands = []
    for i in range(start + 1, end):
        s = lines[i].strip()
        if (not s.endswith(";") or s.startswith(WRAP_SKIP) or lines[i].rstrip().endswith("\\")
                or s.count("(") != s.count(")") or WRAP_DECL.match(s) or s.endswith(":;")):
            continue
        cands.append(i)
    if dead:  # any line a statement may stand before: not a declaration, a label's arm or a continued line
        cands = [i for i in range(start + 1, end + 1) if lines[i].strip() and not WRAP_DECL.match(lines[i].strip())
                 and not lines[i].strip().startswith(("else", "} else", "} while", "{", "#", "/*", "*", "//", "case ", "default"))
                 and lines[i - 1].strip().endswith((";", "{", "}", ":", "*/", ""))]

    def text_of(ops):
        out = list(lines)
        for kind, i in sorted(ops, key=lambda o: (o[1], o[0] != "B"), reverse=True):
            indent = out[i][:len(out[i]) - len(out[i].lstrip())]
            if kind == "W":
                out[i] = indent + "do { " + out[i].strip() + " } while (0);"
            elif kind == "D":
                out[i] = indent + "do { " + out[i].strip()
                out[i + 1] = out[i + 1].rstrip() + " } while (0);"
            elif kind == "X":
                out.insert(i, f"{indent}if ({dead[0]}) {{ {dead[1]} }}")
            else:
                out.insert(i, indent + "do { } while (0);")
        return "\n".join(out)

    def span(op):
        return {op[1], op[1] + 1} if op[0] == "D" else {op[1]}

    sfile = sfile_of(func)

    def score(ops):
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, _ = check_source(func, with_prelude(text_of(ops)), sfile, work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        m = re.match(r"(\d+) of \d+", detail or "")
        n = 0 if status == "MATCH" else int(m.group(1)) if status == "DIFF" and m else \
            100000 if status == "DIFF" else None
        return n, ops, f"{status} {detail}".rstrip()

    def name(ops):
        return " ".join(f"{k}{i + 1}" for k, i in ops) or "base"

    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    base = score(())
    singles = [(("W", i),) for i in cands] + [(("B", i),) for i in cands] + \
              [(("D", i),) for i in cands if i + 1 in cands]
    if dead:
        singles = [(("X", i),) for i in cands]
    print(f"canon {mode}: {func}: base {base[2]}; {len(cands)} statements, {len(singles)} singles", flush=True)
    with ThreadPoolExecutor(jobs) as pool:
        done = [r for r in pool.map(score, singles) if r[0] is not None]
    if not dead and base[0] is not None and not any(r[0] == 0 for r in done):
        keep = [r[1][0] for r in sorted(done, key=lambda r: r[0])
                if r[0] <= base[0]][:int(os.environ.get("RE2_WRAPS_KEEP", "40"))]
        pairs = [(a, b) for x, a in enumerate(keep) for b in keep[x + 1:]
                 if not (span(a) & span(b)) or (a[1] == b[1] and "B" in (a[0], b[0]) and "D" not in (a[0], b[0]))]
        print(f"canon wraps: {len(keep)} singles not worse than the base -> {len(pairs)} pairs", flush=True)
        with ThreadPoolExecutor(jobs) as pool:
            done += [r for r in pool.map(score, pairs) if r[0] is not None]
    done.sort(key=lambda r: (r[0], len(r[1])))
    out = os.path.join(ROOT, "build", f"{mode}_{func}.txt")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(f"{base[0]}\tbase\t{base[2]}\n")
        f.write("".join(f"{n}\t{name(ops)}\t{d}\n" for n, ops, d in done))
    for n, ops, d in done[:8]:
        print(f"  {name(ops)}: {d}  ({'; '.join(lines[i].strip() for _, i in ops)[:110]})")
    print(f"canon {mode}: {len(done)} variants -> {out}")
    return 0 if done and done[0][0] == 0 else 1


def merged(fix=False):
    """Every function still in asm whose .s holds more than one: after a `jr $ra` and its delay slot, an
    `alabel`, or an `addiu $sp, -N` no branch reaches. fix writes each start and size into
    symbol_addrs_ida.txt and an INCLUDE_ASM after the first's; then split, fixasm, build."""
    sym = os.path.join(ROOT, "symbol_addrs_ida.txt")
    with open(sym, encoding="utf-8") as f:
        symbols = f.read()
    found = {}
    for name in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not name.endswith(C_EXT):
            continue
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            text = f.read()
        for m in re.finditer(r'^INCLUDE_ASM\("([^"]+)", (\w+)\);$', text, re.M):
            func = m.group(2)
            p = sfile_of(func)
            if not p or not os.path.exists(p) or function_info(p) is None:
                continue
            fname, size, off, vram = function_info(p)
            with open(p) as f:
                lines = f.read().split("\n")
            starts, prev_ret, label, after_ret = [], 0, None, False
            for l in lines:
                a = re.match(r"\s*alabel (\w+)", l)
                if a:
                    label = a.group(1)
                    continue
                if re.match(r"\s*\.L", l):
                    label = ""
                    continue
                i = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)", l)
                if not i:
                    continue
                addr = int(i.group(1), 16)
                if prev_ret == 1 and addr > vram and addr < vram + size:
                    new = label if label else None
                    stack = i.group(2) == "addiu" and re.match(r"\$sp, \$sp, -", i.group(3))
                    if label is None and (stack or (after_ret and i.group(2) != "nop")):
                        suffix = func.rsplit("_", 1)[-1] if re.search(r"_[a-z]+\d*$", func) else ""
                        new = f"func_{addr:08X}" + (f"_{suffix}" if suffix else "")
                    if new:
                        starts.append((addr, new))
                label = None
                if prev_ret:
                    prev_ret -= 1
                if i.group(2) == "j" or (i.group(2) == "jr" and i.group(3).startswith("$ra")):
                    prev_ret = 2
                    after_ret = i.group(2) == "jr"
            if starts:
                found[func] = (name, m.group(1), vram, size, starts)
    print(f"canon merged: {len(found)} functions hold {sum(len(v[4]) for v in found.values())} more")
    for func, (name, folder, vram, size, starts) in found.items():
        print(f"canon merged: {func} ({size} bytes, src/{name}): {len(starts)} more: "
              + " ".join(n for _, n in starts[:4]) + (" ..." if len(starts) > 4 else ""))
    if not fix:
        return 0
    for func, (name, folder, vram, size, starts) in found.items():
        seg = re.search(rf"^{func} = .*segment:(\w+)", symbols, re.M)
        seg = seg.group(1) if seg else stem_of(name).split("_")[0]
        ends = [a for a, _ in starts] + [vram + size]
        line = re.compile(rf"^{func} = 0x[0-9A-Fa-f]+; // type:func size:0x[0-9A-Fa-f]+", re.M)
        first = f"{func} = 0x{vram:08X}; // type:func size:0x{ends[0] - vram:X}"
        symbols, n = line.subn(first, symbols)
        if not n:
            symbols += first + f" segment:{seg}\n"
        for k, (a, new) in enumerate(starts):
            symbols = re.sub(rf"^{new} = .*\n", "", symbols, flags=re.M)
            symbols += f"{new} = 0x{a:08X}; // type:func size:0x{ends[k + 1] - a:X} segment:{seg}\n"
        path = os.path.join(ROOT, "src", name)
        with open(path, encoding="utf-8") as f:
            lines = f.read().split("\n")
        at = next(i for i, l in enumerate(lines) if l == f'INCLUDE_ASM("{folder}", {func});')
        if lines[at + 1].strip() == "#endif":
            at += 1
        add = [x for _, new in starts for x in ("", f'INCLUDE_ASM("{folder}", {new});')]
        lines[at + 1:at + 1] = add
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(lines))
    with open(sym, "w", encoding="utf-8", newline="\n") as f:
        f.write(symbols)
    return 0


IDIOM_FIXED = {"$zero", "$sp", "$ra", "$at", "$gp", "$k0", "$k1"}
IDIOM_INS = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
IDIOM_STORES = {"sb", "sh", "sw", "swc1", "sdc1", "sd", "swl", "swr"}
IDIOM_MULDIV = {"mult", "multu", "div", "divu", "dmult", "dmultu", "ddiv", "ddivu"}


def idiom_ins(sfile):
    """A function's game instructions from its splat .s: (vram, mnemonic, operands), one per word."""
    out, inside = [], False
    with open(sfile, errors="replace") as f:
        for line in f:
            if line.startswith("glabel "):
                inside = True
                continue
            if line.startswith("endlabel "):
                break
            m = IDIOM_INS.match(line) if inside else None
            if m:
                out.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    return out


def idiom_norm(ins, strict=False):
    """Instructions -> tokens: registers renamed by first use (strict: within their class), symbols,
    labels and frame offsets as placeholders, numbers as N (kept when strict)."""
    out, regs = [], {}
    for ea, m, ops in ins:
        o = re.sub(r"%(?:hi|lo)\([^)]*\)", "S", ops)
        o = re.sub(r"\(\s*-?0x[0-9A-Fa-f]+\s*(?:>>|&)\s*[^)]*\)", "N", o)  # (0x18000 >> 16), (C & 0xFFFF)
        o = re.sub(r"-?(?:0x[0-9A-Fa-f]+|\d+)\(\$sp\)", "F($sp)", o)
        if m in ("jal", "j") or m.startswith("b"):
            o = re.sub(r"(?<![\w$])[A-Za-z_.][\w.]*$", "S", o)  # the target: a label or a function

        def reg(mm):
            r = mm.group(0)
            if r in IDIOM_FIXED:
                return r
            if r == "$fp":
                kind = "S" if strict else "R"
            elif r.startswith("$f"):
                kind = "F"
            elif not strict:
                kind = "R"
            else:
                kind = r[1].upper()
            if r not in regs:
                k = sum(1 for v in regs.values() if v[0] == kind)
                regs[r] = kind + "abcdefghijklmnopqrstuvwxyz"[k % 26] * (1 + k // 26)
            return regs[r]
        o = re.sub(r"\$\w+", reg, o)
        if not strict:
            o = re.sub(r"(?<![\w$])-?(?:0x[0-9A-Fa-f]+|\d+)\b", "N", o)
        o = re.sub(r"\s+", " ", o)
        out.append(f"{m} {o}".strip())
    return out


IDIOM_SAVE = re.compile(r"^\$(?:s[0-7]|fp|ra), -?(?:0x[0-9A-Fa-f]+|\d+)\(\$sp\)$")


def idiom_is_save(m, ops):
    """A save or restore of a saved register in the frame: its register follows from a choice made
    elsewhere, so it is never an anchor and never links a slice."""
    return m in ("sw", "lw", "sd", "ld") and bool(IDIOM_SAVE.match(ops))


IDIOM_MN = {"beqz": "beq", "bnez": "bne", "b": "beq", "negu": "subu", "nop": "sll", "dli": "ori", "li": "addiu",
            "move": "addu", "not": "nor", "bal": "bgezal", "beqzl": "beql", "bnezl": "bnel"}


def idiom_row_key(text):
    """One side of a check diff row (the game's splat text or our objdump text) as (mnemonic, numbers):
    registers and symbols left out, pseudo-ops read as their instruction. The numbers are None where
    either side may show a relocation or a target instead (%hi/%lo, an expression, a branch, a jump)."""
    t = text.strip().lower().replace("$", "")
    if not t:
        return None
    mn, _, ops = t.partition(" ")
    base = IDIOM_MN.get(mn, mn)
    if mn == "nop" or "%hi(" in ops or "%lo(" in ops or ">>" in ops or "&" in ops or base.startswith(("b", "j")):
        return base, None
    nums = tuple(int(x, 0) for x in re.findall(r"(?<![\w.])-?(?:0x[0-9a-f]+|\d+)\b", ops))
    return base, nums


def idiom_same_row(a, b):
    """The same instruction but for registers: equal mnemonics, and equal numbers where both have them."""
    return a is not None and b is not None and a[0] == b[0] and (a[1] is None or b[1] is None or a[1] == b[1])


def idiom_vregs(m, ops):
    """(defs, uses, bases) of one instruction's registers: a memory operand's base apart, the fixed
    registers never linking, HI/LO as two more registers (mult/div set them, mfhi/mflo read them)."""
    if idiom_is_save(m, ops):
        return set(), set(), set()
    parts = [p.strip() for p in ops.split(",")] if ops else []
    bases = {r for p in parts for r in re.findall(r"\((\$\w+)\)", p) if r not in IDIOM_FIXED}
    regs = [[r for r in re.findall(r"\$\w+", re.sub(r"\(\$\w+\)", "", p)) if r not in IDIOM_FIXED] for p in parts]
    flat = {r for rs in regs for r in rs}
    if m in IDIOM_MULDIV:
        return {"$HI", "$LO"}, flat, bases
    if m in ("mfhi", "mflo"):
        return flat, {"$HI" if m == "mfhi" else "$LO"}, bases
    if m in IDIOM_STORES or m.startswith(("b", "j", "c.", "mt", "teq", "tne")):
        return set(), flat, bases
    if not regs:
        return set(), set(), bases
    return set(regs[0]), {r for rs in regs[1:] for r in rs}, bases


def idiom_slice(win, anchor):
    """The instructions of win linked to win[anchor]: through value registers, and through a base
    register the slice itself defined."""
    d, u, b = idiom_vregs(win[anchor][1], win[anchor][2])
    live, defined = d | u, set(d)
    keep, changed = {anchor}, True
    while changed:
        changed = False
        for i, x in enumerate(win):
            if i in keep:
                continue
            d, u, b = idiom_vregs(x[1], x[2])
            if (d | u) & live or b & defined:
                keep.add(i)
                live |= d | u
                defined |= d
                changed = True
    return [x for i, x in enumerate(win) if i in keep]


def idiom_find(ins, query, mnems, strict, gap=4):
    """The first in-order run of mnems in ins (at most gap others between two) whose normalized
    form is query, as its instructions, or None."""
    n = len(mnems)
    for i, x in enumerate(ins):
        if x[1] != mnems[0]:
            continue
        pick, j = [x], i
        for k in range(1, n):
            nxt = next((p for p in range(j + 1, min(len(ins), j + 2 + gap)) if ins[p][1] == mnems[k]), None)
            if nxt is None:
                break
            pick.append(ins[nxt])
            j = nxt
        if len(pick) == n and idiom_norm(pick, strict) == query:
            return pick
    return None


IDIOM_SECTION = re.compile(r"^\s*\.(text|data|rdata|rodata|sdata|bss|sbss|section)\b\s*(\S*)")


def idiom_listing(cfile):
    """({function: its .text offset}, {.text offset: (source path, line)}) for cfile: compiled with -g as
    check compiles it (cpp, cc1, sn_fix), the debug directives taken out of the .s with each kept line's
    `.loc` noted aside (and the INCLUDE_ASM'd asm: only the C's own code is looked up), then assembled
    with a gas listing (-al), which names the .s line behind every word."""
    tc = toolchain_for(os.path.splitext(os.path.basename(cfile))[0])
    work = tempfile.mkdtemp(prefix="canon_idiom_", dir=os.path.join(ROOT, "build"))
    try:
        ifile, sout, sclean, lst, obj = (os.path.join(work, n) for n in ("f.i", "f.s", "g.s", "g.lst", "g.o"))
        rc, o, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-D_LANGUAGE_C",
                          "-D__GNUC__=2", os.path.join(ROOT, cfile), ifile])
        if rc:
            return {}, {}
        lf(ifile)
        rc, o, err = run([tc["cc1"], *tc["cflags"], "-g", ifile, "-o", sout])
        if rc or not os.path.exists(sout):
            return {}, {}
        with open(sout, errors="replace") as f:
            text = f.read()
        # the line directives as comments first: sn_fix drops .loc/.file, a comment it passes through
        text = re.sub(r'^\s*\.file\s+\d+\s+"([^"]+)"\s*$', r"\t#idfile \1", text, flags=re.M)
        text = re.sub(r"^\s*\.loc\s+\d+\s+(\d+).*$", r"\t#idloc \1", text, flags=re.M)
        if tc["snfix"]:  # then what cc1() does after cc1n64
            text = re.sub(r"\$L(\d+)", r".L\1", text)
            if os.environ.get("RE2_SNFIX", "1") == "1":
                text = sn_fix(text)
        else:
            text = kmc_inline(text)
        keep, srcmap, cur, loc = [], [], None, None
        for line in text.split("\n"):
            s = line.strip()
            m = re.match(r"#idfile (.+)$", s)
            if m:
                cur = m.group(1).replace("\\\\", "\\")
                continue
            m = re.match(r"#idloc (\d+)", s)
            if m:
                loc = (cur, int(m.group(1)))
                continue
            if re.match(r"\.(def|begin|bend|endef|stabs|stabn|stabd|include)\b", s) or re.match(r"\$L[be]\d+:", s):
                continue
            keep.append(line)
            srcmap.append(loc)
        with open(sclean, "w", newline="\n") as f:
            f.write("\n".join(keep) + "\n")
        rc, o, err = run([tc["as"], *tc["asflags"], "-I", ROOT, f"-al={lst}", sclean, "-o", obj])
        if rc or not os.path.exists(lst):
            return {}, {}
        rc, o, err = run([NM, obj])
        starts = {}
        for ln in o.splitlines():
            p = ln.split()
            if len(p) == 3 and p[1] in ("T", "t"):
                starts[p[2]] = int(p[0], 16)
        words, section, nxt, lineno = {}, "text", 0, 0
        with open(lst, errors="replace") as f:
            for ln in f:
                m = re.match(r"^\s*(\d+)\s([0-9a-f]{4,})\s([0-9A-F]+)\s?(.*)$", ln)
                c = re.match(r"^\s*(\d+)\s{6,}([0-9A-F]+)\s*$", ln)
                b = re.match(r"^\s*(\d+)\s{14,}(.*)$", ln)
                if m:
                    lineno, addr, hexs, src = int(m.group(1)), int(m.group(2), 16), m.group(3), m.group(4)
                elif c:
                    lineno, addr, hexs, src = int(c.group(1)), nxt, c.group(2), ""
                elif b:
                    lineno, addr, hexs, src = int(b.group(1)), nxt, "", b.group(2)
                else:
                    continue
                d = IDIOM_SECTION.match(src)
                if d:
                    section = d.group(2).lstrip(".").split(",")[0] if d.group(1) == "section" else d.group(1)
                if hexs and section == "text" and 0 < lineno <= len(srcmap):
                    for k in range(len(hexs) // 8):
                        words[addr + 4 * k] = (srcmap[lineno - 1], hexs[8 * k:8 * k + 8])
                if hexs:
                    nxt = addr + len(hexs) // 2
        return starts, words
    finally:
        if os.environ.get("RE2_IDIOM_KEEP"):  # the listing's files kept, to read a failed lookup
            print(f"canon idiom: listing files kept in {work}")
        else:
            shutil.rmtree(work, ignore_errors=True)


def idiom_c_lines(cfile, func, start, pick, cache):
    """The C lines (line, text) that emitted pick, func's hit instructions (its first word at start in
    the game): each word's line from idiom_listing, func matched, so its offsets are the game's."""
    if cfile not in cache:
        cache[cfile] = idiom_listing(cfile)
    starts, words = cache[cfile]
    if func not in starts:
        return []
    game = {}  # the game's words, to check the -g compile reproduces them where the lines are read
    with open(sfile_of(func), errors="replace") as f:
        for ln in f:
            m = re.match(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/", ln)
            if m:
                game[int(m.group(1), 16)] = m.group(2)
    out, seen, unverified = [], set(), 0
    for ea, mn, ops in pick:
        at = words.get(starts[func] + ea - start)
        if not at:
            continue
        loc, word = at
        if "%hi(" not in ops and "%lo(" not in ops and mn not in ("j", "jal") and game.get(ea, word) != word:
            unverified += 1
        if loc and loc[0] and loc not in seen:
            seen.add(loc)
            try:
                with open(loc[0], encoding="utf-8", errors="replace") as f:
                    out.append((loc[1], f.read().split("\n")[loc[1] - 1].strip()))
            except (OSError, IndexError):
                out.append((loc[1], "?"))
    out.sort()
    if unverified:
        out.append((0, f"(unverified: {unverified} of the hit's words differ in the -g compile)"))
    return out


def idiom(func, cfile, index=None, strict=False, before=4, after=6, show=5):
    """idiom: which C the game's own matched code uses for the instructions func differs in."""
    import contextlib
    import glob
    import io
    sfile = sfile_of(func)
    ins = idiom_ins(sfile) if sfile else []
    if not ins:
        print(f"canon idiom: no game asm for {func}")
        return 1
    if index is None:
        with open(cfile) as f:
            csrc = with_prelude(f.read())
        os.environ["RE2_DIFF"] = "1"
        os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                status, detail, words = check_source(func, csrc, sfile, work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        idx, regonly = [], 0
        for ln in buf.getvalue().splitlines():
            r = re.match(r"^\*\s+([0-9A-F]+)\s\s(.{44})\s\s(.*)$", ln)
            if not r:
                continue
            k = int(r.group(1), 16) // 4
            if k >= len(ins) or (ins[k][1].startswith(("b", "j")) and r.group(2).split()[:1] == [ins[k][1]]) \
                    or idiom_is_save(ins[k][1], ins[k][2]):
                continue  # only a branch or call target, or a save: not where the C differs
            if idiom_same_row(idiom_row_key(r.group(2)), idiom_row_key(r.group(3))):
                regonly += 1  # the same instruction in another register
                continue
            idx.append(k)
        if not idx:
            print(f"canon idiom: {func}: {status} {detail}; register-only ({regonly} rows differ only in their "
                  f"registers): the force mode's question, not a lookup")
            return 2
        index = idx[0]
    if isinstance(index, list):  # the named words alone
        win = [ins[i] for i in index if i < len(ins)]
        first = index[0]
    else:
        lo, hi = max(0, index - before), min(len(ins), index + after + 1)
        win = idiom_slice(ins[lo:hi], index - lo)
        first = index
    query = idiom_norm(win, strict)
    mnems = [x[1] for x in win]
    print(f"canon idiom: {func}, game word {first} ({'strict' if strict else 'loose'}), the query:")
    for x, q in zip(win, query):
        print(f"    {x[0]:08X}  {x[1]:<7} {x[2]:<40}  {q}")
    defined = {}
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "*.c")) + glob.glob(os.path.join(ROOT, "src", "*.cpp"))):
        with open(path, encoding="utf-8", errors="replace") as f:
            for name in re.findall(r"^[A-Za-z][\w \*]*?\b(\w+)\s*\([^;{]*\)\s*\{", f.read(), re.M):
                defined.setdefault(name, os.path.relpath(path, ROOT).replace("\\", "/"))
    hits = []
    for path in sorted(glob.glob(os.path.join(ROOT, "asm", "matchings", "**", "*.s"), recursive=True)):
        name = os.path.splitext(os.path.basename(path))[0]
        if name == func or name not in defined:
            continue
        other = idiom_ins(path)
        if len(other) < len(query):
            continue
        pick = idiom_find(other, query, mnems, strict)
        if pick:
            hits.append((name, defined[name], other[0][0], pick))
    print(f"canon idiom: {len(hits)} matched functions hold this window")
    for name, cf, start, pick in hits:
        print(f"    {name}  ({cf}, at {pick[0][0]:08X})")
    cache = {}
    for name, cf, start, pick in hits[:show]:
        lines = idiom_c_lines(cf, name, start, pick, cache)
        print(f"--- {name} ({cf}): the C that emitted it" + ("" if lines else ": its lines not found"))
        for line, src in lines:
            print(f"    {line:5d}  {src}")
    return 0


# cc1n64.exe (SN64, 1998-06-09 build), read in IDA: global.c's allocno_compare,
# its first two instructions, allocno_reg, and the .text slack after the code
FORCE_COMPARE, FORCE_BACK, FORCE_CAVE = 0x4B8380, 0x4B838A, 0x52EBA0
FORCE_ORIG = bytes.fromhex("8B4424048B1520705600")  # mov eax,[esp+4]; mov edx,[allocno_n_refs]
FORCE_TEXT_VSIZE, FORCE_TEXT_RAW = 0x12DBA0, 0x12DC00


# local-alloc's four qty comparators: (entry, the bytes the jump displaces, the args are pointers)
FORCE_LOCAL = [(0x4B6660, bytes.fromhex("8B4C24088B442404"), False),
               (0x4B6730, bytes.fromhex("8B4424048B15146E5600"), True),
               (0x4B6800, bytes.fromhex("8B0D3C6E5600"), False),
               (0x4B6910, bytes.fromhex("8B4C24088B442404"), True)]
FORCE_QTY_FIRST_REG = 0x566E34
FORCE_SECTION_VA = 0x579000  # the new section's address (the image's old end)


def force_local_stub(va, entry, displaced, ptrs, pseudo):
    """x86 for one qty comparator at va: the qty whose qty_first_reg is pseudo sorts first (-1 / +1),
    else the displaced instructions run and the code jumps back."""
    import struct
    imm = struct.pack("<i", pseudo)
    deref = bytes.fromhex("8B00") if ptrs else b""
    a = bytes.fromhex("8B442404") + deref + b"\x8B\x0D" + struct.pack("<I", FORCE_QTY_FIRST_REG) \
        + bytes.fromhex("8B0481") + b"\x3D" + imm
    b = bytes.fromhex("8B442408") + deref + bytes.fromhex("8B0481") + b"\x3D" + imm
    back = entry + len(displaced)
    c_len = len(displaced) + 5
    je1 = bytes([0x74, len(b) + 2 + c_len])
    je2 = bytes([0x74, c_len + 4])
    at_jmp = va + len(a) + 2 + len(b) + 2 + len(displaced)
    c = displaced + b"\xE9" + struct.pack("<i", back - (at_jmp + 5))
    return a + je1 + b + je2 + c + bytes.fromhex("83C8FFC3") + bytes.fromhex("B801000000C3")


FORCE_ADJUST, FORCE_ADJUST_ORIG = 0x4D86C0, bytes.fromhex("A154CA5600")  # mov eax, [reload_completed]
FORCE_RELOAD_COMPLETED, FORCE_INSN_PRIORITY = 0x56CA54, 0x569740


def force_sched_stub(va, pins):
    """x86 for adjust_priority's wrapper at va: the original body (through a trampoline), then, before
    reload, INSN_PRIORITY[uid] = value for each (uid, value) pin."""
    import struct
    body = b""
    for uid, value in pins:
        body += b"\x3D" + struct.pack("<i", uid) + bytes([0x75, 13]) + b"\x8B\x0D" \
            + struct.pack("<I", FORCE_INSN_PRIORITY) + b"\xC7\x04\x81" + struct.pack("<i", value)
    head = bytes.fromhex("8B44240450")  # mov eax,[esp+4]; push eax
    tramp_at = va + len(head) + 5 + 3 + 7 + 2 + 7 + len(body) + 1
    code = head + b"\xE8" + struct.pack("<i", tramp_at - (va + len(head) + 5)) + bytes.fromhex("83C404") \
        + b"\x83\x3D" + struct.pack("<I", FORCE_RELOAD_COMPLETED) + b"\x00" + bytes([0x75, 7 + len(body)]) \
        + bytes.fromhex("8B442404" "8B4008") + body + b"\xC3"
    assert va + len(code) == tramp_at
    return code + FORCE_ADJUST_ORIG + b"\xE9" + struct.pack("<i", FORCE_ADJUST + 5 - (tramp_at + 10))


FORCE_RANK, FORCE_RANK_ORIG = 0x4D83D0, bytes.fromhex("8B4424088B4C2404")  # mov eax,[esp+8]; mov ecx,[esp+4]


def force_rank_stub(va, pins, pins2=()):
    """x86 for rank_for_schedule's wrapper at va: INSN_PRIORITY of each of the two compared insns set to its
    (uid, value) pin, from PINS before reload (sched1) and from PINS2 after it (sched2); then the displaced
    instructions and a jump back."""
    import struct

    def pinning(table):
        body = b""
        for uid, value in table:
            body += b"\x3D" + struct.pack("<i", uid) + bytes([0x75, 13]) + b"\x8B\x0D" \
                + struct.pack("<I", FORCE_INSN_PRIORITY) + b"\xC7\x04\x81" + struct.pack("<i", value)
        uid_of = lambda off: bytes.fromhex("8B4424") + bytes([off]) + bytes.fromhex("8B00" "8B4008")
        return uid_of(4) + body + uid_of(8) + body
    one, two = pinning(pins), pinning(pins2)
    one += b"\xE9" + struct.pack("<i", len(two))  # sched1's pins set: past sched2's to the displaced code
    code = b"\x83\x3D" + struct.pack("<I", FORCE_RELOAD_COMPLETED) + b"\x00" \
        + b"\x0F\x85" + struct.pack("<i", len(one)) + one + two + FORCE_RANK_ORIG
    at_jmp = va + len(code)
    return code + b"\xE9" + struct.pack("<i", FORCE_RANK + len(FORCE_RANK_ORIG) - (at_jmp + 5))


FORCE_LREG, FORCE_LREG_ORIG = 0x4B75AD, bytes.fromhex("8B442444" "8B4C2440")  # find_free_reg: the reg found
FORCE_GREG, FORCE_GREG_ORIG = 0x4B95BD, bytes.fromhex("33C9" "3BD9" "0F8CBF010000")  # find_reg: best_reg in ebx
FORCE_GREG_NONE, FORCE_ALLOCNO_REG = 0x4B9786, 0x567030  # find_reg's return (the jl's target); allocno_reg
FORCE_HARD_REG_CONFLICTS = 0x56700C  # the pointer to hard_reg_conflicts[] (3 words an allocno), find_reg 0x4B8DE3


def force_lreg_stub(va, pins):
    """x86 at find_free_reg's success path: edi (the register found) becomes R for the qty whose qty_first_reg
    is P, for each (P, R) pin; then the displaced code and a jump back."""
    import struct
    code = bytes.fromhex("8B442434") + b"\x8B\x0D" + struct.pack("<I", FORCE_QTY_FIRST_REG) \
        + bytes.fromhex("8B0481")  # eax = qty_first_reg[qty], qty the third argument
    for p, r in pins:
        code += b"\x3D" + struct.pack("<i", p) + bytes([0x75, 5]) + b"\xBF" + struct.pack("<i", r)
    code += FORCE_LREG_ORIG
    at = va + len(code)
    return code + b"\xE9" + struct.pack("<i", FORCE_LREG + len(FORCE_LREG_ORIG) - (at + 5))


def force_greg_stub(va, pins):
    """x86 at find_reg's store of best_reg: ebx becomes R when allocno_reg[allocno (ebp)] is P, for each (P, R)
    pin, and so does find_reg's best_reg slot (var_4C, [esp+10h] here), which the conflict marking after the
    store reloads; then the displaced test (its jl re-aimed) and a jump back."""
    import struct
    code = b"\xA1" + struct.pack("<I", FORCE_ALLOCNO_REG) + bytes.fromhex("8B04A8")  # eax = allocno_reg[ebp]

    def pin(p, r):  # cmp eax, P; jne over; R in hard_reg_conflicts[ebp]: jnz over; mov ebx, R; mov [esp+10h], ebx
        rest = b"\x8B\x0D" + struct.pack("<I", FORCE_HARD_REG_CONFLICTS) + bytes.fromhex("8D546D00") \
            + bytes.fromhex("F78491") + struct.pack("<i", (r >> 5) * 4) + struct.pack("<I", 1 << (r & 31))
        tail = b"\xBB" + struct.pack("<i", r) + bytes.fromhex("895C2410")  # (ecx, edx: set before use after)
        rest += bytes([0x75, len(tail)]) + tail
        return b"\x3D" + struct.pack("<i", p) + bytes([0x75, len(rest)]) + rest
    mains = b"".join(pin(p, r) for p, r, retry in pins if not retry)
    if mains:  # greg: only in the main pass; in a retry it would pin a spilled pseudo back on the spill register
        code += bytes.fromhex("837C247000") + bytes([0x75, len(mains)]) + mains  # cmp [esp+70h], 0; jne over
    retries = b"".join(pin(p, r) for p, r, retry in pins if retry)
    if retries:  # rgreg: only when find_reg's `retrying` (arg 5, [esp+70h]) is set: retry_global_alloc
        code += bytes.fromhex("837C247000") + bytes([0x74, len(retries)]) + retries  # cmp [esp+70h], 0; je over
    code += bytes.fromhex("33C9" "3BD9")
    at = va + len(code)
    code += b"\x0F\x8C" + struct.pack("<i", FORCE_GREG_NONE - (at + 6))
    at = va + len(code)
    return code + b"\xE9" + struct.pack("<i", FORCE_GREG + len(FORCE_GREG_ORIG) - (at + 5))


def force_cc1(pseudo, local=-1, sched=()):
    """A copy of cc1n64.exe in build/cc1n64_force/ whose global allocator sorts PSEUDO first, whose
    local allocator sorts the qty of pseudo LOCAL first (-1: none), and whose sched1 sets each (uid,
    value) pin's priority after adjust_priority, or an error string."""
    import struct
    src = TOOLCHAINS["sn64"]["cc1"]
    with open(src, "rb") as f:
        data = bytearray(f.read())
    fo = lambda va: va - 0x401000 + 0x400  # .text: VA 0x401000 is file offset 0x400
    for entry, displaced, ptrs in FORCE_LOCAL + [(FORCE_ADJUST, FORCE_ADJUST_ORIG, False),
                                                 (FORCE_RANK, FORCE_RANK_ORIG, False),
                                                 (FORCE_LREG, FORCE_LREG_ORIG, False),
                                                 (FORCE_GREG, FORCE_GREG_ORIG, False)]:
        if data[fo(entry):fo(entry) + len(displaced)] != displaced:
            return f"{src}: the code at 0x{entry:X} is not the one the hook was read from"
    sched2 = [(p[0], p[1]) for p in sched if len(p) == 3 and p[2] == 2]  # (uid, value, 2): a sched2 pin
    lregs = [(p[0], p[1]) for p in sched if len(p) == 3 and p[2] == "l"]  # (pseudo, reg, "l"): lreg
    gregs = [(p[0], p[1], p[2] == "r") for p in sched if len(p) == 3 and p[2] in ("g", "r")]  # greg / rgreg
    sched = [(p[0], p[1]) for p in sched if len(p) == 2]
    if len(sched) > 3 or len(sched2) > 3 or len(lregs) > 3 or len(gregs) > 3:
        return "at most 3 pins of each kind (sched, sched2, lreg, greg and rgreg together)"
    e = struct.unpack_from("<I", data, 0x3C)[0]
    nsec, optsize = struct.unpack_from("<H", data, e + 6)[0], struct.unpack_from("<H", data, e + 20)[0]
    table = e + 24 + optsize
    if nsec != 4 or struct.unpack_from("<I", data, e + 24 + 56)[0] != FORCE_SECTION_VA - 0x400000 \
            or any(data[table + 40 * 4:table + 40 * 5]):
        return f"{src}: the section table is not the one the hook was read from"
    while len(data) % 0x200:
        data.append(0)
    raw_at = len(data)
    hooks = set(os.environ.get("RE2_FORCE_HOOKS", "first,local,adjust,rank,lreg,greg").split(","))
    if not lregs:
        hooks.discard("lreg")
    if not gregs:
        hooks.discard("greg")
    if local < 0:  # no pin: no hook (-1 is a scratch qty's qty_first_reg, so a stub with -1 is a pin)
        hooks -= {"local", "local0", "local1", "local2", "local3"}
    if pseudo < 0:
        hooks.discard("first")
    if not sched:
        hooks.discard("adjust")
        if not sched2:
            hooks.discard("rank")
    stubs, va = b"", FORCE_SECTION_VA
    for k, (entry, displaced, ptrs) in enumerate(FORCE_LOCAL):
        if "local" not in hooks and f"local{k}" not in hooks:  # local0..local3: one comparator alone
            continue
        s = force_local_stub(va, entry, displaced, ptrs, local)
        data[fo(entry):fo(entry) + len(displaced)] = b"\xE9" + struct.pack("<i", va - (entry + 5)) \
            + b"\x90" * (len(displaced) - 5)
        stubs += s
        va += len(s)
    if "adjust" in hooks:
        s = force_sched_stub(va, list(sched))
        data[fo(FORCE_ADJUST):fo(FORCE_ADJUST) + 5] = b"\xE9" + struct.pack("<i", va - (FORCE_ADJUST + 5))
        stubs += s
        va += len(s)
    if "rank" in hooks:
        s = force_rank_stub(va, sched, sched2)
        data[fo(FORCE_RANK):fo(FORCE_RANK) + len(FORCE_RANK_ORIG)] = b"\xE9" \
            + struct.pack("<i", va - (FORCE_RANK + 5)) + b"\x90" * (len(FORCE_RANK_ORIG) - 5)
        stubs += s
        va += len(s)
    for kind, entry, orig, make, kind_pins in (("lreg", FORCE_LREG, FORCE_LREG_ORIG, force_lreg_stub, lregs),
                                               ("greg", FORCE_GREG, FORCE_GREG_ORIG, force_greg_stub, gregs)):
        if kind in hooks:
            s = make(va, kind_pins)
            data[fo(entry):fo(entry) + len(orig)] = b"\xE9" + struct.pack("<i", va - (entry + 5)) \
                + b"\x90" * (len(orig) - 5)
            stubs += s
            va += len(s)
    assert len(stubs) <= 0x400, len(stubs)
    data += stubs + b"\0" * (0x400 - len(stubs))
    data[table + 40 * 4:table + 40 * 5] = struct.pack("<8sIIIIIIHHI", b".force", 0x400,
                                                     FORCE_SECTION_VA - 0x400000, 0x400, raw_at,
                                                     0, 0, 0, 0, 0x60000020)
    struct.pack_into("<H", data, e + 6, 5)
    struct.pack_into("<I", data, e + 24 + 56, FORCE_SECTION_VA - 0x400000 + 0x1000)
    if data[fo(FORCE_COMPARE):fo(FORCE_COMPARE) + 10] != FORCE_ORIG and data[fo(FORCE_COMPARE)] != 0xE9:
        return f"{src}: allocno_compare's bytes are not the ones the hook was read from"
    if any(data[fo(FORCE_CAVE):fo(FORCE_CAVE) + 96]):
        return f"{src}: the .text slack at 0x{FORCE_CAVE:X} is not empty"
    imm = struct.pack("<i", pseudo)
    stub = (bytes.fromhex("8B442404" "8B00" "8B0D30705600" "8B0481" "3D") + imm + bytes.fromhex("741F")
            + bytes.fromhex("8B442408" "8B00" "8B0481" "3D") + imm + bytes.fromhex("7413")
            + FORCE_ORIG + b"\xE9" + struct.pack("<i", FORCE_BACK - (FORCE_CAVE + 53))
            + bytes.fromhex("83C8FF" "C3" "B801000000" "C3"))
    assert len(stub) == 63
    if "first" in hooks:
        data[fo(FORCE_CAVE):fo(FORCE_CAVE) + len(stub)] = stub
        data[fo(FORCE_COMPARE):fo(FORCE_COMPARE) + 10] = b"\xE9" \
            + struct.pack("<i", FORCE_CAVE - (FORCE_COMPARE + 5)) + b"\x90" * 5
    old, new = struct.pack("<I", FORCE_TEXT_VSIZE), struct.pack("<I", FORCE_TEXT_RAW)
    at = [k for k in range(0, 0x400 - 3) if data[k:k + 4] == old]
    if len(at) != 1:
        return f"{src}: the .text virtual size is not found once in the header"
    data[at[0]:at[0] + 4] = new
    d = os.path.join(ROOT, "build", "cc1n64_force", str(os.getpid()))  # one copy per process: jobs side by side
    os.makedirs(d, exist_ok=True)
    out = os.path.join(d, "cc1n64.exe")
    with open(out, "wb") as f:
        f.write(data)
    return out


def force_first(func, cfile, pseudo, local=False, fixed=(-1, -1, ())):
    """check with cc1n64's global allocator (local: local-alloc's qty order) taking PSEUDO first
    (force_cc1), with FIXED = (global pseudo, local pseudo, sched pins) held for the other kinds. -1 is
    the control."""
    what = f"pseudo {pseudo} allocated first{' (local-alloc)' if local else ''}"
    g, l, s = fixed
    return force_run(func, cfile, what, *((g, pseudo) if local else (pseudo, l)), s)


def force_sched(func, cfile, pins):
    """check with sched1's priority of each (uid, value) pin set after adjust_priority (force_cc1)."""
    what = "sched " + (" ".join(f"{p[0]}:{p[1]}" + ({2: " (sched2)", "l": " (lreg)", "g": " (greg)",
                                                       "r": " (rgreg)"}[p[2]]
                                                     if len(p) == 3 else "") for p in pins)
                       if pins else "unpinned")
    return force_run(func, cfile, what, -1, -1, pins)


def force_sched_all(func, cfile, phase=1, held=(-1, -1, ())):
    """sched=all (phase 2: sched2=all): each uid of trace's sched1 order pinned low, then top, with HELD =
    (global pseudo, local pseudo, sched pins) held fixed."""
    g, l, hp = held
    force_sched = lambda f, c, pins: force_run(f, c, "sched " + " ".join(map(str, list(hp) + pins)), g, l,
                                               list(hp) + pins)
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        trace(func, cfile)
    m = re.search(r"sched1 order \(uids\): ([\d ]+)", buf.getvalue())
    if not m:
        print(f"canon force: {func}: no sched1 order in trace's output")
        return 1
    uids = list(dict.fromkeys(int(u) for u in m.group(1).split()))

    def verdict(text):
        last = text.strip().splitlines()[-1] if text.strip() else ""
        v = re.search(r"\b(MATCH|DIFF .*|ERROR.*|does not compile.*)$", last)
        return v.group(1) if v else last
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        force_sched(func, cfile, [])
    base = verdict(out.getvalue())
    found = []
    kind = "sched2" if phase == 2 else "sched"
    print(f"canon force: {func}: {len(uids)} sched1 uids ({kind} pins), unpinned {base}")
    for u in uids:
        for name, v in (("low", 1), ("top", 0x7F000002)):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                rc = force_sched(func, cfile, [(u, v, 2) if phase == 2 else (u, v)])
            res = verdict(out.getvalue())
            if res != base:
                print(f"    {kind}={u}:{name:<4} {res}")
            if rc == 0:
                found.append(f"{u}:{name}")
    print(f"canon force: {func}: {len(found)} {kind} pins give a MATCH" + (f": {' '.join(found)}" if found else ""))
    return 0 if found else 1


def force_reg_all(func, cfile, kind, held=(-1, -1, ())):
    """greg=all (kind "g") / lreg=all ("l"): each global (local) pseudo of trace's list pinned to every other
    register in turn, with HELD = (global pseudo, local pseudo, pins) fixed; prints the nearer ones and every
    MATCH."""
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        trace(func, cfile)
    name = "every" if kind == "g" else "local"  # global allocates what local-alloc left, local-labelled or not
    rows = []
    for ln in buf.getvalue().splitlines():
        m = re.match(r"^\s+(\d+): uses \d+, live \d+, .*\b" + ("(?:global|local)" if kind == "g" else "local")
                     + r", priority \d+ -> ([$\w]+)", ln)
        if m and int(m.group(1)) not in [p for p, _ in rows]:
            rows.append((int(m.group(1)), m.group(2)))
    g, l, hp = held

    def words(pins):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = force_run(func, cfile, "", g, l, list(hp) + pins)
        last = out.getvalue().strip().splitlines()[-1] if out.getvalue().strip() else ""
        m = re.search(r"DIFF (\d+) of", last)
        return rc, (0 if rc == 0 else int(m.group(1)) if m else None), last.split(": ", 1)[-1]
    rc, base, text = words([])
    regs = list(range(2, 26)) + [30]
    print(f"canon force: {func}: {len(rows)} {name} pseudos x {len(regs)} registers ({kind}reg pins), "
          f"unpinned {text}")
    found = []
    for p, cur in rows:
        for r in regs:
            if FORCE_REGS.get(cur.lstrip("$").lower()) == r:
                continue
            rc, n, text = words([(p, r, kind)])
            who = next(k for k, v in FORCE_REGS.items() if v == r)
            if rc == 0 or (n is not None and base is not None and n < base):
                print(f"    {kind}reg={p}:{who:<3} (was {cur}) {text.split(' with ', 1)[-1]}", flush=True)
            if rc == 0:
                found.append(f"{p}:{who}")
    print(f"canon force: {func}: {len(found)} {kind}reg pins give a MATCH" + (f": {' '.join(found)}" if found else ""))
    return 0 if found else 1


def force_pairs(func, cfile, sweeps, top=30):
    """pairs: every compatible pair of the TOP single pins (from the sweep outputs SWEEPS) whose verdict
    differs from the unpinned one, checked together."""
    import contextlib
    import io
    import itertools
    words = lambda v: 0 if v == "MATCH" else int(m.group(1)) if (m := re.match(r"DIFF (\d+) of", v)) else 10 ** 6

    def verdict(text):
        last = text.strip().splitlines()[-1] if text.strip() else ""
        v = re.search(r"\b(MATCH|DIFF .*|ERROR.*|does not compile.*)$", last)
        return v.group(1) if v else last
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        force_run(func, cfile, "unpinned", -1, -1, ())
    base = verdict(out.getvalue())
    singles = {}
    for path in sweeps:
        with open(path, encoding="utf-8", errors="replace") as f:
            for ln in f:
                m = re.match(r"^\s+(first|local|sched2|sched)=(\d+)(?::(low|top))?\s+(MATCH|DIFF [^(]*?)\s*(?:\(|$)", ln)
                if m and m.group(4).strip() != base:
                    singles[(m.group(1), int(m.group(2)), m.group(3))] = m.group(4).strip()
    pins = sorted(singles, key=lambda p: (words(singles[p]), p))[:top]
    print(f"canon force: {func}: unpinned {base}; {len(singles)} single pins change it, the nearest {len(pins)} paired")
    results = []
    for a, b in itertools.combinations(pins, 2):
        kinds = [a[0], b[0]]
        if kinds.count("first") > 1 or kinds.count("local") > 1 or (a[0] == b[0] and a[1] == b[1]):
            continue
        g, l, sched = -1, -1, []
        for kind, n, lv in (a, b):
            if kind == "first":
                g = n
            elif kind == "local":
                l = n
            else:
                v = 1 if lv == "low" else 0x7F000002
                sched.append((n, v, 2) if kind == "sched2" else (n, v))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            force_run(func, cfile, "pair", g, l, sched)
        res = verdict(out.getvalue())
        name = " ".join(f"{k}={n}" + (f":{lv}" if lv else "") for k, n, lv in (a, b))
        results.append((words(res), name, res))
        if res == "MATCH" or words(res) < words(base):
            print(f"    {name:<34} {res}", flush=True)
    results.sort()
    print(f"canon force: {func}: {len(results)} pairs, {sum(r[2] == 'MATCH' for r in results)} MATCH; nearest:")
    for w, name, res in results[:10]:
        print(f"    {name:<34} {res}")
    return 0 if any(r[2] == "MATCH" for r in results) else 1


def force_run(func, cfile, what, pseudo, local, sched=()):
    """check FUNC with a force_cc1 copy in place of cc1n64; prints WHAT and the verdict."""
    out = force_cc1(pseudo, local, sched)
    if not os.path.isabs(out) or not os.path.exists(out):
        print(f"canon force: {out}")
        return 1
    with open(cfile) as f:
        csrc = with_prelude(f.read())
    tc = toolchain_for(os.path.basename(os.path.dirname(sfile_of(func))))
    if tc["cc1"] != TOOLCHAINS["sn64"]["cc1"]:
        print(f"canon force: {func} is not built with cc1n64")
        return 1
    os.environ["RE2_DIFF"] = "1"
    work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
    saved, saved_flags = tc["cc1"], tc["cflags"]
    tc["cc1"] = out
    tc["cflags"] = saved_flags + ["-g"]  # trace's uid space: -g's line notes take uids
    try:
        status, detail, words = check_source(func, csrc, sfile_of(func), work)
    finally:
        tc["cc1"], tc["cflags"] = saved, saved_flags
        shutil.rmtree(work, ignore_errors=True)
        shutil.rmtree(os.path.dirname(out), ignore_errors=True)  # this process's copy, written again next run
    print(f"canon force: {func} with {what}: {status}{' ' + detail if detail else ''}")
    return 0 if status == "MATCH" else 1


def force_all(func, cfile, local=False, fixed=(-1, -1, ())):
    """first=all (local=all): each global (local) pseudo of trace's list tried first in turn, with FIXED
    pins of the other kinds held."""
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        trace(func, cfile)
    kind = "local" if local else "global"
    pseudos = []
    for ln in buf.getvalue().splitlines():
        m = re.match(r"^\s+(\d+): uses (\d+), live (\d+), .*\b" + kind + r", priority (\d+) -> (\S+)", ln)
        if m and int(m.group(1)) not in [p for p, _ in pseudos]:
            pseudos.append((int(m.group(1)), ln.strip()))
    if not pseudos:
        print(f"canon force: {func}: no {kind} pseudo in trace's list")
        return 1
    found = []
    for p, line in pseudos:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = force_first(func, cfile, p, local, fixed)
        res = out.getvalue().strip().splitlines()[-1].split(": ", 2)[-1] if out.getvalue().strip() else "?"
        print(f"    {'local' if local else 'first'}={p:<4} {res:<26} ({line[:70]})")
        if rc == 0:
            found.append(p)
    print(f"canon force: {func}: {len(found)} of {len(pseudos)} {kind} pseudos give a MATCH when first"
          + (f": {' '.join(map(str, found))}" if found else ""))
    return 0 if found else 1


def force_pins(value):
    """sched=VALUE's pins as [(uid, priority)], or None when malformed (`none` is no pin)."""
    pins = []
    for p in filter(None, ("" if value == "none" else value).split(",")):
        uid, _, v = p.partition(":")
        n = {"low": 1, "top": 0x7F000002}.get(v)
        if not uid.isdigit() or (n is None and not re.fullmatch(r"-?\d+", v)):
            return None
        pins.append((int(uid), n if n is not None else int(v)))
    return pins


def force_args(args):
    """(global pseudo, local pseudo, sched pins, which kind is `all` or None) from force's pin arguments,
    or None when one is malformed."""
    g, l, pins, every = -1, -1, [], None
    for a in args:
        k, _, v = a.partition("=")
        if k in ("first", "local") and v == "all":
            every = k
        elif k in ("first", "local") and re.fullmatch(r"-?\d+", v):
            g, l = (int(v), l) if k == "first" else (g, int(v))
        elif k in ("sched", "sched2") and v != "all":
            p = force_pins(v)
            if p is None:
                return None
            pins = pins + (p if k == "sched" else [(u, x, 2) for u, x in p])  # (u, x, 2): a sched2 pin
        elif k in ("lreg", "greg", "rgreg") and re.fullmatch(r"\d+:\$?\w+", v):  # (pseudo, hard reg, "l"/"g"/"r")
            p, _, r = v.partition(":")
            n = int(r) if r.isdigit() else FORCE_REGS.get(r.lstrip("$").lower())
            if n is None or not 0 <= n < 0x4C:
                return None
            pins = pins + [(int(p), n, k[0])]
        else:
            return None
    return g, l, pins, every


FORCE_REGS = {"zero": 0, "at": 1, "v0": 2, "v1": 3, "a0": 4, "a1": 5, "a2": 6, "a3": 7,
              **{f"t{k}": 8 + k for k in range(8)}, **{f"s{k}": 16 + k for k in range(8)},
              "t8": 24, "t9": 25, "gp": 28, "sp": 29, "fp": 30, "s8": 30, "ra": 31}


def force(func, cfile, pins):
    """force: FUNC checked with its named locals pinned to registers in a copy (a measurement; register
    asm never goes in src)."""
    with open(cfile) as f:
        text = f.read()
    body = function_text(text, func)
    if body is None:
        print(f"canon force: no definition of {func} in {cfile}")
        return 1
    new = body
    for var, reg in pins:
        n = FORCE_REGS.get(reg.lstrip("$").lower())
        if n is None:
            print(f"canon force: {reg} is not a register name (v0, a3, t0, s1, fp ...)")
            return 1
        decl = re.compile(r"^(\s+)((?:(?:const|volatile|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*"
                          r"(?:\s*\*+\s*|\s+))" + re.escape(var) + r"(\s*(?:=[^;]*)?;)", re.M)
        new2, k = decl.subn(lambda m: f'{m.group(1)}register {m.group(2)}{var} asm("${n}"){m.group(3)}', new, count=1)
        if not k:
            print(f"canon force: no declaration of {var} alone in {func} (one declarator a line)")
            return 1
        new = new2
    csrc = with_prelude(text.replace(body, new, 1))
    os.environ["RE2_DIFF"] = "1"
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
    try:
        status, detail, words = check_source(func, csrc, sfile_of(func), work)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    what = " ".join(f"{v}={r}" for v, r in pins) or "nothing pinned"
    print(f"canon force: {func} with {what}: {status}{' ' + detail if detail else ''}")
    return 0 if status == "MATCH" else 1


def mergeround(prefix, count):
    """Every wt/<prefix><n> with new commits merged into HEAD, in UTC; a conflict is
    aborted and listed for the hand. Then build and nonmatching are the proof."""
    env = dict(os.environ, TZ="UTC")
    merged, conflicts = [], []
    for k in range(1, count + 1):
        b = f"wt/{prefix}{k}"
        rc, out, err = run(["git", "rev-list", "--count", f"HEAD..{b}"], cwd=ROOT)
        if rc or int(out) == 0:
            continue
        p = subprocess.run(["git", "merge", "-q", "--no-edit", b], cwd=ROOT, env=env, capture_output=True,
                           text=True, creationflags=FLAGS)
        if p.returncode:
            rc, out, err = run(["git", "diff", "--name-only", "--diff-filter=U"], cwd=ROOT)
            conflicts.append(f"{b}: {' '.join(out.split()) or p.stderr.strip()[:200]}")
            run(["git", "merge", "--abort"], cwd=ROOT)
        else:
            merged.append(b)
    print(f"canon merge: {len(merged)} merged: {' '.join(merged)}")
    for c in conflicts:
        print("canon merge: CONFLICT " + c)
    return 1 if conflicts else 0


def worklists(todo_file, count, prefix):
    """TODO (canon todo's OUT) split into COUNT lists PREFIX<n>_list.txt: a file has one owner, the
    heaviest files placed first on the lightest list, each list in TODO's order, nearest first."""
    weight, rows = {}, []
    with open(todo_file, encoding="utf-8") as f:
        for line in f:
            p = line.split()
            rows.append(p)
            weight[p[0]] = weight.get(p[0], 0) + int(p[2])
    owner, load = {}, [0] * count
    for name in sorted(weight, key=lambda n: -weight[n]):
        k = load.index(min(load))
        owner[name] = k
        load[k] += weight[name]
    for k in range(count):
        kept = [" ".join(p) for p in rows if owner[p[0]] == k]
        with open(f"{prefix}{k + 1}_list.txt", "w", encoding="utf-8", newline="\n") as f:
            f.write("".join(l + "\n" for l in kept))
        print(f"canon lists: {prefix}{k + 1}_list.txt {len(kept)} functions, {load[k]:,} bytes, "
              f"{sum(1 for n in owner if owner[n] == k)} files")
    return 0


def seeds(out, skip_runs=()):
    """A JSON list of every bare INCLUDE_ASM function whose m2c draft compiled, nearest first, in
    rounds of one function per file; each with a seed file (its src file, the draft parked in it)."""
    import json
    tried = set()
    for run in skip_runs:
        d = os.path.join(ROOT, "permuter", "runs", run)
        tried |= {n[:-5] for n in os.listdir(d) if n.endswith(".json")} if os.path.isdir(d) else set()
    m2c = os.path.join(ROOT, "build", "m2c")
    dist = {}
    with open(os.path.join(m2c, "results.tsv"), encoding="utf-8") as f:
        for row in f:
            p = row.rstrip("\n").split("\t")
            if len(p) < 3 or p[1] != "DIFF":
                continue
            m = re.match(r"(\d+) of (\d+) words", p[2])
            if m:
                dist[p[0]] = (0, int(m.group(1)) / int(m.group(2)), int(m.group(1)))
            else:
                m = re.match(r"size 0x([0-9A-F]+), the game's 0x([0-9A-F]+)", p[2])
                if m:
                    dist[p[0]] = (1, abs(int(m.group(1), 16) - int(m.group(2), 16)), 0)
    drafts = {}
    for d, _, files in os.walk(m2c):
        for n in files:
            if n.endswith(C_EXT):
                drafts[stem_of(n)] = os.path.join(d, n)
    declared = set()
    for d, _, files in os.walk(os.path.join(ROOT, "include")):
        for n in files:
            if n.endswith(".h"):
                with open(os.path.join(d, n), encoding="utf-8", errors="replace") as f:
                    declared |= set(re.findall(r"\b[A-Za-z_]\w*\b", f.read()))
    seeddir = os.path.join(ROOT, "permuter", "seeds")
    os.makedirs(seeddir, exist_ok=True)
    byfile = {}
    for name in sorted(os.listdir(os.path.join(ROOT, "src"))):
        if not name.endswith(C_EXT):
            continue
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            stext = f.read()
        lines = stext.split("\n")
        words = set(re.findall(r"\b[A-Za-z_]\w*\b", stext)) | declared
        for k, l in enumerate(lines):
            if not l.startswith("INCLUDE_ASM(") or (k >= 1 and lines[k - 1].strip() == "#else"):
                continue
            m = re.search(r",\s*(\w+)\s*\)", l)
            if not m or m.group(1) in tried or m.group(1) not in dist or m.group(1) not in drafts:
                continue
            func = m.group(1)
            with open(drafts[func], encoding="utf-8", errors="replace") as f:
                dtext = f.read()
            definition = function_text(dtext, func)
            if definition is None:
                continue
            ext = []
            for e in dtext.split("\n"):
                n = re.search(r"\b(\w+)\s*(\(|\[|;)", e)
                if (e.startswith("extern ") or "/* extern */" in e) and n and n.group(1) not in words:
                    ext.append(e)
            note = (f"/* m2c draft (canon seeds; build/m2c, permuter/m2c): the starting point, not yet "
                    f"checked in this file */")
            body = "\n".join([note, '#include "m2c_macros.h"'] + ext + [""] + [definition])
            seed = os.path.join(seeddir, func + ".c")
            with open(seed, "w", encoding="utf-8", newline="\n") as f:
                f.write(park_bare(stext, func, body))
            byfile.setdefault(name, []).append((dist[func], {"file": "src/" + name, "func": func, "seed": seed.replace("\\", "/")}))
    rounds = []
    for name, rows in byfile.items():
        for n, (d, r) in enumerate(sorted(rows, key=lambda x: x[0])):
            if n == len(rounds):
                rounds.append([])
            rounds[n].append((d, r))
    stem = out[:-5] if out.endswith(".json") else out
    total = 0
    for n, rnd in enumerate(rounds, 1):
        rnd.sort(key=lambda x: x[0])
        total += len(rnd)
        with open(f"{stem}-{n}.json", "w", encoding="utf-8", newline="\n") as f:
            json.dump([r for _, r in rnd], f, indent=1)
    print(f"canon seeds: {total} bare INCLUDE_ASM functions with a compiling m2c draft in {len(byfile)} files; "
          f"{len(rounds)} rounds: " + ", ".join(f"{stem}-{n}.json ({len(r)})" for n, r in enumerate(rounds, 1)))
    return 0


# --- same, vary, castout: the compiler's output of whole files compared with a state that matches

SAME_DIR = os.path.join("build", "scratch", "same")


def same_compile(cfile, out, text=None, tc=None):
    """cpp + cc1 (or cc1plus) of cfile, or of text in its place, to out: (error or None, cc1's warnings)."""
    if tc is None:
        tc = toolchain_for(os.path.splitext(os.path.basename(cfile))[0])
        if os.environ.get("RE2_CXX") == "1" and tc["cc1"] == CC1 and not tc.get("lib"):
            tc = TOOLCHAINS["snpp"]
    i, c = out[:-2] + ".i", out[:-2] + "_v.c"
    src = os.path.join(ROOT, cfile)
    if text is not None:
        src = c
        with open(c, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    rc, _, err = run([tc["cppexe"], *tc["cpp"], "-I", os.path.join(ROOT, "include"), "-I", os.path.join(ROOT, "src"),
                      "-D_LANGUAGE_C", "-D__GNUC__=2", src, i], cwd=ROOT)
    if text is not None:
        os.remove(c)
    if rc:
        return "cpp: " + err[:300], 0
    if os.path.exists(out):
        os.remove(out)
    lf(i)
    rc, _, err = cc1(i, out, tc=tc)
    os.remove(i)
    if rc or not os.path.exists(out):
        return "cc1: " + "; ".join(x for x in err.splitlines() if not re.search(
            r"warning|In function|t top level|In file included", x))[:500], 0
    return None, err.count("warning")


def same_lines(body):
    """A function's lines without what does not make a byte: comments, line notes, frames; its labels numbered anew."""
    labels, out = {}, []
    for line in body.splitlines():
        line = "" if line.strip().startswith("#") else line.split("#")[0].strip()
        if not line or line.startswith((".mask", ".frame", ".fmask", ".loc", ".set", ".stab", ".def", ".bend", ".file")):
            continue
        line = re.sub(r"[$.]L(?:sn_[a-z]+|[A-Z]*)\d+", lambda m: "L%d" % labels.setdefault(m.group(0), len(labels)), line)
        out.append(re.sub(r"\s+", " ", line))
    return out


def same_split(sfile):
    """{function: its lines, "(.data)" and each other section: the rest, numbers as bytes whatever the directive} of a
    compiler output, without the number of a function's own static (Flg.26)."""
    with open(sfile, errors="replace") as f:
        text = f.read()
    funcs, rest, at = {}, [], 0
    for m in re.finditer(r"^\s*\.ent\s+(\w+).*?^\s*\.end\s+\1[^\n]*\n", text, re.M | re.S):
        funcs[m.group(1)] = [re.sub(r"\b([A-Za-z_]\w*)\.\d+\b", r"\1", x) for x in same_lines(m.group(0))]
        rest.append(text[at:m.start()])
        at = m.end()
    data, section = {}, ".text"
    for line in same_lines("".join(rest) + text[at:]):
        s = re.match(r"\.(text|data|rdata|sdata|bss)$|\.section (\S+?)(?:,|$)", line)
        if s:
            section = "." + s.group(1) if s.group(1) else s.group(2)
            continue
        if line.startswith((".globl", ".extern")):
            continue
        line = re.sub(r"\b([A-Za-z_]\w*)\.\d+\b", r"\1", line)
        out = data.setdefault(section, [])
        m = re.match(r"\.(word|half|byte|space|dword)\s+(-?(?:0x[0-9a-fA-F]+|\d+))$", line)
        value = int(m.group(2), 0) if m else 0
        if not m or (m.group(1) == "space" and value >= 4096):
            out.append(line)
        elif m.group(1) == "space":
            out += ["00"] * value
        else:
            n = {"word": 4, "half": 2, "byte": 1, "dword": 8}[m.group(1)]
            out += ["%02x" % b for b in (value & ((1 << 8 * n) - 1)).to_bytes(n, "big")]
    for section, out in data.items():
        funcs["(%s)" % section] = out
    return funcs


def same_distance(a, b):
    return sum(max(j - i, n - k) for op, i, j, k, n in
               difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if op != "equal")


def same_path(which, stem, ext=".s"):
    return os.path.join(ROOT, SAME_DIR, which, stem + ext)


def same(args):
    """same base: every src/*.c compiled as it is now, a state that MATCHES. same [FILE ...]: compiled again, and
    the functions whose output is not base's. KMC's files are left out: only the build covers them."""
    base = args[:1] == ["base"]
    files = args[1:] if base else args
    files = [f if "/" in f else "src/" + f for f in files] or \
        sorted("src/" + n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith(C_EXT))
    files = [f for f in files if "kmc" not in toolchain_for(os.path.splitext(os.path.basename(f))[0])["cc1"]]
    for which in ("base", "now"):
        os.makedirs(os.path.join(ROOT, SAME_DIR, which), exist_ok=True)
    stem = lambda f: os.path.splitext(os.path.basename(f))[0]
    with ThreadPoolExecutor(3) as pool:
        errors = list(pool.map(lambda f: same_compile(f, same_path("base" if base else "now", stem(f)))[0], files))
    differ = 0
    for f, error in zip(files, errors):
        if error:
            print("ERR", f, error)
        elif not base:
            was, now = same_split(same_path("base", stem(f))), same_split(same_path("now", stem(f)))
            names = [k for k in sorted(set(was) | set(now)) if was.get(k) != now.get(k)]
            differ += len(names)
            if names:
                print(f, " ".join("%s(%d)" % (k, same_distance(was.get(k, []), now.get(k, []))) for k in names))
            if os.environ.get("RE2_DIFF"):
                for k in names:
                    print("==", k)
                    print("\n".join(difflib.unified_diff(was.get(k, []), now.get(k, []), lineterm="", n=2)))
    bad = sum(1 for e in errors if e)
    print("canon same: %d files%s, %d do not compile%s" % (len(files), " kept as the base" if base else "", bad,
                                                         "" if base else ", %d functions differ" % differ))
    return 1 if bad or differ else 0


def c_functions(text):
    """[(name, start, end)] of the function definitions in a C file's text, K&R ones included."""
    found, last = [], 0
    for m in re.finditer(
            r"^[A-Za-z][^\n;=]*?\b(\w+)\([^;{}]*\)\s*(?:\n(?: +[^\n{}()]*;\n)+)?\{\n", text, re.M):
        if m.start() >= last:  # not a second header of the same body, under an #else
            last = text.index("\n}\n", m.start()) + 3
            found.append((m.group(1), m.start(), last))
    return found


def without_bodies(text):
    """text with each function's body gone and its prototype left (cc1 compiles a function on its own); an inline's
    body stays."""
    out, at = [], 0
    for _, start, end in c_functions(text):
        head = text[start:text.index("{", start)].rstrip()
        if re.search(r"\binline\b|__inline", head):
            continue
        out.append(text[at:start] + ("" if head.endswith(";") else head + ";\n"))  # K&R: its prototype is elsewhere
        at = end
    return "".join(out) + text[at:]


def vary(args):
    """vary FILE FUNC VARFILE [APPLY]: many forms of one function compiled at once (0.1 s each), nearest first.
    VARFILE is Python that sets V = [(name, [(old, new), ...] or a function text -> text), ...]; it is given F,
    FUNC's text. The distance is in instructions from `same base`'s output. APPLY names the form to write."""
    cfile, func, varfile = args[:3]
    cfile = cfile if "/" in cfile else "src/" + cfile
    stem = os.path.splitext(os.path.basename(cfile))[0]
    with open(os.path.join(ROOT, cfile), encoding="utf-8", newline="") as f:
        raw = f.read()
    text = raw.replace("\r\n", "\n")
    start, end = next((a, b) for n, a, b in c_functions(text) if n == func)
    env = {"F": text[start:end], "text": text}
    with open(varfile, encoding="utf-8") as f:
        exec(compile(f.read(), varfile, "exec"), env)
    was = same_split(same_path("base", stem))[func]
    before = without_bodies(text[:start])
    forms = [v for v in env["V"] if len(args) < 4 or v[0] == args[3]]
    os.makedirs(os.path.join(ROOT, SAME_DIR, "now"), exist_ok=True)

    def one(item):
        k, (name, change) = item
        new = text[start:end]
        if callable(change):
            new = change(new)
        else:
            for old, put in change:
                if new.count(old) != 1:
                    return 99999, name, "the old text is there %d times: %s" % (new.count(old), old[:60]), None, []
                new = new.replace(old, put)
        out = same_path("now", "%s_v%d" % (stem, k))
        error, _ = same_compile(cfile, out, before + new)
        if error:
            return 99998, name, error[:160], None, []
        now = same_split(out).get(func, [])
        os.remove(out)
        return same_distance(was, now), name, "", new, now

    with ThreadPoolExecutor(3) as pool:
        found = sorted(pool.map(one, enumerate(forms)), key=lambda r: r[0])
    print("canon vary: %s, %d forms" % (func, len(found)))
    for r in found[:int(os.environ.get("RE2_TOP", "12"))]:
        print("%6d  %s  %s" % r[:3])
    if os.environ.get("RE2_DIFF") and found and found[0][3]:
        print("\n".join(list(difflib.unified_diff(was, found[0][4], lineterm="", n=2))[2:]))
    if len(args) == 4 and found and found[0][3]:
        new = text[:start] + found[0][3] + text[end:]
        with open(os.path.join(ROOT, cfile), "w", encoding="utf-8", newline="") as f:
            f.write(new.replace("\n", "\r\n") if "\r\n" in raw else new)
        print("written:", found[0][1])
    return 0


CXX_LOOP = re.compile(r"^( *)for \(([^;\n]*);;([^)\n]*)\) \{\n((?:\1    [^\n]*;(?: */\*[^\n]*\*/)?\n)*)\n?"
                      r"\1    if \(([^\n]*)\) \{\n\1        break;\n\1    \}\n", re.M)


def cxx_plain(text):
    """TEXT with each `for (;;) { declarations; if (x) { break; } ...` as `while (!x)` or `for (a; !x; b)`."""
    turned = {">=": "<", "<=": ">", "==": "!=", "!=": "==", "<": ">=", ">": "<="}

    def unless(c):
        m = re.fullmatch(r"--(\w+) == -1", c)
        if m:
            return m.group(1) + "-- != 0"
        m = re.fullmatch(r"(.+?) (>=|<=|==|!=|<|>) (.+)", c)
        if m and "&&" not in c and "||" not in c:
            return "%s %s %s" % (m.group(1), turned[m.group(2)], m.group(3))
        return "!(%s)" % c

    def plain(m):
        ind, first, step, decls, stop = m.groups()
        if re.search(r"[=(]", decls):  # it does something before the test: no plain loop
            return m.group(0)
        head = "for (%s; %s;%s) {" % (first, unless(stop), step) if first or step else "while (%s) {" % unless(stop)
        return ind + head + "\n" + decls + ("\n" if decls else "")
    return CXX_LOOP.sub(plain, text)


def cxx_files(args):
    """cxx [write] [FILE ...]: a line per file: C++ errors, or the functions that differ from `same
    base` as C++ with plain loops; `loops`: the odd ones made plain, each with its distance as C++ and as C."""
    write = args[:1] == ["write"]
    files = [f if "/" in f else "src/" + f for f in args[1:] if write] or [f if "/" in f else "src/" + f for f in args] or \
        sorted("src/" + n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith(C_EXT))
    kinds = {f: toolchain_for(os.path.splitext(os.path.basename(f))[0]) for f in files}
    files = [f for f in files if kinds[f]["cc1"] in (CC1, TOOLCHAINS["snpp"]["cc1"]) and not kinds[f].get("lib")]
    os.makedirs(os.path.join(ROOT, SAME_DIR, "now"), exist_ok=True)
    cxx = {**TOOLCHAINS["snpp"], "cpp": TOOLCHAINS["zlib"]["cpp"]}

    def one(f):
        stem = os.path.splitext(os.path.basename(f))[0]
        with open(os.path.join(ROOT, f), encoding="utf-8") as g:
            text = g.read()
        plain = cxx_plain(text)
        was = same_split(same_path("base", stem))
        old, new = ({n: b[i:j] for n, i, j in c_functions(b)} for b in (text, plain))
        loops, out = [n for n in old if old[n] != new.get(n)], {}
        for name, tc in (("C++", cxx), ("C", TOOLCHAINS["sn64"])):
            if name == "C" and not loops:
                continue
            path = same_path("now", "%s_%s" % (stem, "cxx" if name == "C++" else "c"))
            error = same_compile(f, path, plain, tc=tc)[0]
            if error:
                return f, error[:200], loops, {}, text, plain
            now = same_split(path)
            out[name] = {n: same_distance(was[n], now.get(n, [])) for n in was if was[n] != now.get(n)}
        return f, None, loops, out, text, plain
    with ThreadPoolExecutor(3) as pool:
        rows = list(pool.map(one, files))
    for f, error, loops, out, text, plain in rows:
        if error:
            print("%-24s not C++: %s%s" % (f, error, "; %d odd loops' functions" % len(loops) if loops else ""))
            continue
        rest = {n: d for n, d in out["C++"].items() if n not in loops}
        print("%-24s %s%s" % (f, "differ as C++: " + " ".join("%s(%d)" % r for r in rest.items()) if rest else "the same",
                              "; loops: " + " ".join("%s C++ %d C %d" % (n, out["C++"].get(n, 0), out["C"].get(n, 0))
                                                     for n in loops) if loops else ""))
        if write:
            good = [n for n in loops if not out["C++"].get(n)]
            new = {n: plain[i:j] for n, i, j in c_functions(plain)}
            for n, i, j in reversed(c_functions(text)):
                if n in good:
                    text = text[:i] + new[n] + text[j:]
            with open(os.path.join(ROOT, f), encoding="utf-8", newline="") as g:
                crlf = "\r\n" in g.read()
            with open(os.path.join(ROOT, f), "w", encoding="utf-8", newline="\r\n" if crlf else "\n") as g:
                g.write(text)
            print("    written:", " ".join(good) or "none")
    return 0


# --- home: a file's tables where the ROM's order puts them

def home_scan(text, at, end):
    """[(kind, name, start, end)] of what stands at file level in text[at:end]: "pp" preprocessor lines, "data" a
    definition with a value, "decl" the rest. A comment goes with what follows it."""
    items, start, depth, i = [], at, 0, at
    while i < end:
        c = text[i]
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        if text.startswith("//", i):
            i = text.index("\n", i)
            continue
        if c == "#" and depth == 0 and text[text.rfind("\n", 0, i) + 1:i].strip() == "":
            j = text.index("\n", i)
            while text[j - 1] == "\\":
                j = text.index("\n", j + 1)
            items.append(("pp", None, start, j + 1))
            start = i = j + 1
            continue
        if c in "\"'":
            i += 1
            while text[i] != c:
                i += 2 if text[i] == "\\" else 1
        elif c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        elif c == ";" and depth == 0:
            j = text.find("\n", i)
            j = end if j < 0 else j + 1
            code = re.sub(r"/\*.*?\*/|//[^\n]*", "", text[start:i + 1], flags=re.S).strip()
            head = code.split("=", 1)[0]
            m = re.search(r"\(\s*\*\s*(\w+)", head) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", head.rstrip("; \n"))
            data = "=" in code and not re.match(r"(extern|typedef)\b", code)
            items.append(("data" if data else "decl", m.group(1) if m else None, start, j))
            start = i = j
            continue
        i += 1
    if text[start:end].strip():
        items.append(("decl", None, start, end))
    return items


def home_uses(name, body):
    """Whether a function's body uses the file's NAME, not a member or a local of that name."""
    body = re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"", " ", body, flags=re.S)
    if re.search(r"(?m)^\s+(?!return|goto|else|case)(?:static |const |struct )*[A-Za-z_]\w*[ \*]+(?:[\w\[\]]+, *\**)*%s\s*(?:\[[^\]]*\]\s*)*[;=,]" % name, body):
        return False
    return bool(re.search(r"(?<![.\w])(?<!->)%s\b" % name, body))


def home_file(cfile, statics, headers):
    """The new text of cfile and what went where, or None."""
    with open(os.path.join(ROOT, cfile), encoding="utf-8", newline="") as f:
        text = f.read().replace("\r\n", "\n")
    fns = c_functions(text)
    if not fns:
        return None
    end = fns[-1][2]
    items = home_scan(text, end, len(text))
    if any(k == "pp" and re.match(r"\s*#\s*(if|else|el|endif)", text[a:b].lstrip()) for k, _, a, b in items):
        return None
    zero = lambda a, b: bool(re.search(r"= (\{ ?0 ?\}|0|NULL);", text[a:b]))
    n = len(items)                                      # the zeros at the end stay: C++ writes those last by itself
    while n and (items[n - 1][0] == "decl" or items[n - 1][0] == "data" and zero(*items[n - 1][2:])):
        n -= 1
    items = items[:n]
    if not items:
        return None
    tail = text[items[-1][3]:].strip("\n")
    index = {name: k for k, (name, _, _) in enumerate(fns)}
    users = {it: [k for k, (_, a, b) in enumerate(fns) if home_uses(it[1], text[a:b])] for it in items if it[0] == "data"}
    where = {}
    for it, u in users.items():                         # the owners the symbols name
        for k, (fn, _, _) in enumerate(fns):
            if (fn, it[1]) in statics and u in ([k], []):
                where[it] = k
    low = [max((where[x] for x in items[:i] if x in where), default=None) for i in range(len(items))]
    high = [min((where[x] for x in items[i + 1:] if x in where), default=len(fns)) for i in range(len(items))]
    top, before, inside, late, floor = [], {}, {}, [], 0
    for i, it in enumerate(items):
        if it in where:
            inside.setdefault(where[it], []).append(it)
        elif low[i] is None:
            top.append(it)
        else:
            u = users.get(it, [])
            shared = it[1] and any(re.search(r"(?m)^extern [^\n]*\b%s\b" % it[1], h) for h in headers.values())
            if len(u) == 1 and max(low[i], floor) <= u[0] <= high[i] and not shared:
                inside.setdefault(u[0], []).append(it)
                floor = u[0]
            else:                                       # above its first user, but not past its neighbours in the ROM
                k = min(max(low[i] + 1, floor, min([high[i]] + u)), high[i])
                before.setdefault(k, []).append(it)
                floor = k
                if u and u[0] < k:                      # a function above uses it: its extern stays
                    late.append(it)
    out = text[:end].rstrip("\n") + "\n" + ("\n" + tail + "\n" if tail else "")
    piece = lambda its: "\n\n".join(text[a:b].strip("\n") for _, _, a, b in its)
    ops = []
    lead = lambda pos: home_lead(text, pos)
    protos, first = [], lead(fns[0][1])                 # the functions a moved table names before they are defined
    types = {}                                          # and the types and macros that stand between functions
    for k in range(1, len(fns)):
        for kind, _, a, b in home_scan(text, fns[k - 1][2], fns[k][1]):
            code = re.sub(r"/\*.*?\*/|//[^\n]*", "", text[a:b], flags=re.S).strip()
            m = re.match(r"#\s*define\s+(\w+)", code) if kind == "pp" else \
                (re.match(r"typedef [^{;]*\(\s*\*\s*(\w+)\)", code) or
                 re.search(r"\b(\w+)\s*(?:\[[^\]]*\])?;$", code)) if code.startswith("typedef") else \
                re.match(r"extern [^;(]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;", code)
            if m:
                types[m.group(1)] = (a, b)
    need, words = [], set(re.findall(r"\w+", " ".join(text[a:b] for _, _, a, b in items)))
    while True:
        more = [n for n in types if n in words and n not in need]
        if not more:
            break
        need += more
        for n in more:
            words |= set(re.findall(r"\w+", text[slice(*types[n])]))
    need.sort(key=lambda n: types[n])
    used = " ".join(re.sub(r"/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"", " ", text[a:b], flags=re.S) for _, _, a, b in items)
    for fn, a, _ in fns:
        if re.search(r"\b%s\b" % fn, used) and "::" not in text[a:text.index("{", a)]:
            old = r"(?m)^[A-Za-z][^\n;{}=]*?\b%s\([^;{}]*\);[^\n]*\n" % fn
            if any(re.search(old, h) for h in headers.values()) or re.search(old, text[:first]):
                continue
            protos.append(re.sub(r"\s*\n\s*", " ", text[a:text.index("{", a)]).rstrip() + ";\n")
    if top or protos or need:
        ops.append((first, "".join(text[slice(*types[n])].strip("\n") + "\n\n" for n in need) + "".join(protos) + ("\n" if protos else "") + (piece(top) + "\n\n" if top else "")))
    for k, its in before.items():
        ops.append((lead(fns[k][1]) if k < len(fns) else end, piece(its) + "\n\n"))
    for k, its in inside.items():
        a = text.index("{\n", fns[k][1]) + 2
        block = ""
        for _, _, s, e in its:
            d = text[s:e].strip("\n")
            m = re.search(r"(?m)^(?!/|\s|\*|#)(?!static )", d)
            d = d[:m.start()] + "static " + d[m.start():] if m else d
            block += "".join("    " + l + "\n" if l and not l.startswith("#") else l + "\n" for l in d.split("\n"))
        nl = "" if re.match(r"    (?!return|goto)[A-Za-z_][\w ]*[ \*]+[\w\[\]\*]+( = [^;]*)?;", text[a:]) else "\n"
        ops.append((a, block + nl))
    ops += [(types[n][0], types[n][1]) for n in need]
    for pos, new in sorted(ops, key=lambda x: x[0], reverse=True):
        out = out[:pos] + (new + out[pos:] if isinstance(new, str) else out[new:])
    for line in protos:                                 # one declaration of each is enough
        at = out.index(line) + len(line)
        out = out[:at] + re.sub(r"(?m)^" + re.escape(line.rstrip("\n")) + r"[^\n]*\n", "", out[at:])
    names = [it[1] for it in items if it[0] == "data" and it not in late]
    for name in names:
        out = re.sub(r"(?m)^extern [^\n;]*?(?<![\w])%s(?:\[[^;\n]*)?(?:\)\([^;\n]*\))?;[^\n]*\n" % name, "", out)
    text2 = re.sub(r"\n{3,}", "\n\n", out)
    return text2, len(top), len(late), {fns[k][0]: [x[1] for x in v] for k, v in inside.items()}, sum(len(v) for v in before.values())


def home_lead(text, pos):
    """Where the comment above the function at pos starts."""
    head = text[:pos].rstrip("\n")
    if text[len(head):pos].count("\n") == 1:
        if head.endswith("*/"):
            return head.rindex("/*")
        while head.rsplit("\n", 1)[-1].startswith("//"):
            pos = head.rindex("\n") + 1 if "\n" in head else 0
            head = text[:pos].rstrip("\n") if text[pos - 2:pos] != "\n\n" else ""
    return pos


def home(args):
    """home [-s STATICS] FILE ...: tables from below the code to where they were written; STATICS lists FUNC NAME, a
    function's own statics by the game's symbols. Then `same` says whether the ROM's order held."""
    statics = set()
    if args[:1] == ["-s"]:
        with open(args[1], encoding="utf-8") as f:
            statics = {tuple(l.split()[:2]) for l in f if l.strip()}
        args = args[2:]
    headers = {}
    for d, _, names in os.walk(os.path.join(ROOT, "include")):
        for n in names:
            with open(os.path.join(d, n), encoding="utf-8", errors="replace") as f:
                headers[n] = f.read()
    for f in args:
        f = f if "/" in f else "src/" + f
        r = home_file(f, statics, headers)
        if not r:
            print("canon home:", f, "nothing to place")
            continue
        with open(os.path.join(ROOT, f), "w", encoding="utf-8", newline="\n") as o:
            o.write(r[0])
        print("canon home: %s %d above the code, %d between functions, %d of those below a function that uses them, inside: %s" % (
            f, r[1], r[4], r[2], "; ".join("%s (%s)" % (k, ", ".join(v)) for k, v in r[3].items()) or "none"))
    return 0


def castout(args):
    """castout [FILE ...]: every cast to a number type and every & 0xFF / & 0xFFFF in a function taken out in turn; it
    stays out where the output is still `same base`'s and cc1 warns no more than before."""
    types = "s8|u8|s16|u16|s32|u32"
    files = [f if "/" in f else "src/" + f for f in args] or \
        sorted("src/" + n for n in os.listdir(os.path.join(ROOT, "src")) if n.endswith(C_EXT))
    call = r"(?:[\w\])]|\b(?:if|while|switch|for))\s*"

    def closing(text, i):
        depth = 0
        for j in range(i, len(text)):
            depth += (text[j] == "(") - (text[j] == ")")
            if depth == 0:
                return j
        return -1

    def stands_alone(text, a, b):
        return re.search(r"(?:[^=!<>]=|[-+*/|&^]=|[(,]|\breturn|<<=|>>=)$", text[:a].rstrip()) and \
            text[b:].lstrip()[:1] in ";),"

    def one(cfile):
        stem = os.path.splitext(os.path.basename(cfile))[0]
        if "kmc" in toolchain_for(stem)["cc1"] or not os.path.exists(same_path("base", stem)):
            return cfile, 0, 0
        with open(os.path.join(ROOT, cfile), encoding="utf-8", newline="") as f:
            raw = f.read()
        text = raw.replace("\r\n", "\n")
        was = same_split(same_path("base", stem))
        out = same_path("now", stem + "_c")
        tried = gone = 0

        def output(before, body, func):
            error, warnings = same_compile(cfile, out, before + body)
            return (None, 0) if error else (same_split(out).get(func), warnings)

        for k in range(len(c_functions(text)) - 1, -1, -1):
            func, start, end = c_functions(text)[k]
            body = text[start:end]
            if re.search(r"\binline\b", body[:body.index("{")]) or func not in was:
                continue
            quiet = [m.span() for m in re.finditer(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\])*\"", body, re.S)]
            spots = [m.span() for m in re.finditer(
                r"\((?:%s)\) ?(?=[A-Za-z_(*&~\-])| & (?:0x[fF]{2}|0x[fF]{4})\b" % types, body)
                if m.start() > body.index("{") and not body[:m.start()].endswith("sizeof") and
                not any(a <= m.start() < b for a, b in quiet)]
            if not spots:
                continue
            before = without_bodies(text[:start])
            now, warned = output(before, body, func)
            if now != was[func]:
                continue
            for i, j in reversed(spots):
                forms = []
                if body[i] == "(":
                    if body[j] == "(":
                        e = closing(body, j)
                        if e > 0 and stands_alone(body, i, e + 1):
                            forms.append(body[:i] + body[j + 1:e] + body[e + 1:])
                    elif body[:i].endswith("(") and not re.search(call + r"\($", body[:i]):
                        e = closing(body, i - 1)
                        if e > 0 and re.fullmatch(r"[\w.>\[\]\-]+", body[j:e]):
                            forms.append(body[:i - 1] + body[j:e] + body[e + 1:])
                else:
                    p = body.rfind("(", 0, i)
                    if body[j] == ")" and p >= 0 and closing(body, p) == j and not re.search(call + "$", body[:p]) and \
                            re.fullmatch(r"[\w.>\[\]\-]+", body[p + 1:i]):
                        forms.append(body[:p] + body[p + 1:i] + body[j + 1:])
                forms.append(body[:i] + body[j:])
                for form in forms:
                    tried += 1
                    now, count = output(before, form, func)
                    if now == was[func] and count <= warned:
                        body, warned, gone = form, count, gone + 1
                        break
            text = text[:start] + body + text[end:]
        if gone:
            with open(os.path.join(ROOT, cfile), "w", encoding="utf-8", newline="") as f:
                f.write(text.replace("\n", "\r\n") if "\r\n" in raw else text)
        return cfile, tried, gone

    with ThreadPoolExecutor(3) as pool:
        for cfile, tried, gone in pool.map(one, files):
            if tried:
                print("%s: %d tried, %d out" % (cfile, tried, gone), flush=True)
    return 0


def main():
    args = sys.argv[1:]
    if args[:1] == ["seeds"] and len(args) >= 2:
        return seeds(args[1], args[2:])
    if args[:1] == ["land"] and len(args) == 2:
        return land(args[1])
    if args[:1] == ["land"] and len(args) == 3 and args[2] == "closer":
        return land_closer(args[1])
    if args[:1] == ["parked"] and len(args) >= 2:
        return parked(args[1], args[2:])
    if args[:1] == ["setup"]:
        return setup()
    if args[:1] == ["m2cfields"] and len(args) == 4:
        return m2cfields(args[1], args[2], args[3])
    if args[:2] == ["fields", "settle"] and len(args) >= 3:
        pairs = []
        for p in args[2:]:
            with open(p, encoding="utf-8") as f:
                pairs += [l.split()[:2] for l in f if l.strip() and not l.startswith("#")]
        return 0 if fields_settle(pairs, os.path.join(ROOT, "build", "canon_fields.log")) else 1
    if args[:2] == ["fields", "type"] and len(args) == 3 and ":" in args[2]:
        name, line = args[2].rsplit(":", 1)
        with open(os.path.join(ROOT, "src", name), encoding="utf-8") as f:
            text = f.read().split("\n")
        cache = {}
        for m in re.finditer(r"(->|\.)(\w+)\b", text[int(line) - 1]):
            print(f"canon fields type: {m.group(0)} at {m.start(1)}: "
                  f"{base_type(text, int(line), m.start(1), None, cache)}")
        return 0
    if args[:2] == ["fields", "merge"] and len(args) in (5, 6) and args[5:] in ([], ["dry"]):
        return fields_merge(args[2], args[3], args[4], dry=args[5:] == ["dry"])
    if args[:2] == ["fields", "batch"] and len(args) >= 3:
        files = [a for a in args[2:] if a != "dry"]
        return fields_batch(files, dry="dry" in args[2:]) if files else 2
    if args[:1] == ["fields"] and len(args) == 4:
        return fields(*args[1:])
    if args[:1] == ["params"] and len(args) == 2:
        return params(args[1])
    if args[:1] == ["names"] and [a for a in args[1:] if a != "dry"]:
        return names_batch([a for a in args[1:] if a != "dry"], dry="dry" in args[1:])
    if args[:1] == ["comments"] and (len(args) == 2 or (len(args) == 4 and args[2] == "apply")):
        return comments(args[1], args[3] if len(args) == 4 else None)
    if args[:1] == ["datac"] and len(args) >= 2 and all(a in ("dry", "keep") or a.startswith("types=") for a in args[2:]):
        return datac(args[1], dry="dry" in args[2:], keep="keep" in args[2:],
                     given=next((a[len("types="):] for a in args[2:] if a.startswith("types=")), None))
    if args[:1] == ["refield"] and len(args) >= 3:
        return refield(args[1], args[2:])
    if args[:1] == ["rom"]:
        rest = args[1:]
        jobs = 2
        if "-j" in rest:
            k = rest.index("-j")
            jobs = int(rest[k + 1])
            rest = rest[:k] + rest[k + 2:]
        return rom(rest[0] if rest else os.path.join(ROOT, "baserom.us.z64"), jobs)
    if args[:1] == ["trace"] and len(args) == 3:
        return trace(args[1], args[2])
    if args[:1] == ["trace"] and len(args) > 3:
        pinned = force_args(args[3:])
        if not pinned or pinned[3]:
            print("canon trace: pins are first=N local=N sched=U:V sched2=U:V (no =all)")
            return 1
        out = force_cc1(*pinned[:3])
        if not os.path.isabs(out) or not os.path.exists(out):
            print(f"canon trace: {out}")
            return 1
        global CC1
        saved = CC1
        CC1 = out
        try:
            return trace(args[1], args[2])
        finally:
            CC1 = saved
            shutil.rmtree(os.path.dirname(out), ignore_errors=True)
    if args[:1] == ["permqueue"] and len(args) == 3:
        return permqueue(args[1], int(args[2]))
    if args[:1] == ["rename"]:
        return rename()
    if args[:1] == ["unfake"] and len(args) == 3:
        return unfake(args[1], args[2])
    if args[:1] == ["treenames"] and len(args) == 3:
        return treenames(args[1], args[2])
    if args[:1] == ["namecheck"] and len(args) >= 2:
        hold = {h for a in args[1:] if a.startswith("hold=") for h in a[5:].split(",") if h}
        return namecheck([a for a in args[1:] if not a.startswith("hold=")], {stem_of(h) if h.endswith(C_EXT) else h for h in hold})
    if args[:1] == ["hasmclean"] and len(args) == 2:
        return hasmclean(args[1])
    if args[:1] == ["scheck"] and len(args) in (3, 4):
        return scheck(args[1], args[2], args[3] if len(args) == 4 else None)
    if args[:1] == ["rodatamove"] and len(args) == 2:
        rodatamove(args[1])
        return 0
    if args[:1] == ["movefiles"] and len(args) == 3:
        return movefiles(args[1], args[2])
    if args[:1] == ["locals"] and len(args) in (2, 3) and args[2:] in ([], ["dry"]):
        return locals_mode(args[1], len(args) == 3)
    if args[:1] == ["filenames"] and len(args) in (2, 3) and args[2:] in ([], ["dry"]):
        return filenames(args[1], len(args) == 3)
    if args[:1] == ["address"]:
        return address_report()
    if args[:1] == ["done"]:
        return done_report()
    if args[:1] == ["hdrclash"]:
        return hdrclash()
    if args[:1] == ["protos"]:
        return protos()
    if args[:1] == ["oneproto"] and len(args) == 2:
        return oneproto(args[1])
    if args[:1] == ["nonmatching"]:
        return nonmatching(args[1] if len(args) > 1 else None)
    if args[:1] == ["tablecalls"]:
        return tablecalls(args[1:] == ["fix"])
    if args[:1] == ["merged"]:
        return merged(args[1:] == ["fix"])
    if args[:1] == ["merge"] and len(args) == 3:
        return mergeround(args[1], int(args[2]))
    if args[:1] == ["lists"] and len(args) == 4:
        return worklists(args[1], int(args[2]), args[3])
    if args[:1] == ["todo"] and len(args) in (2, 4):
        return todo(args[1], int(args[3]) if len(args) == 4 else 3)
    if args[:1] == ["checkc"] and len(args) in (2, 4):
        return checkc(args[1], int(args[3]) if len(args) == 4 else 3)
    if args[:1] == ["force"] and len(args) == 4 and args[3] in ("first=all", "local=all"):
        return force_all(args[1], args[2], local=args[3] == "local=all")
    if args[:1] == ["force"] and len(args) >= 5 and args[3] == "pairs":
        tops = [a for a in args[4:] if a.startswith("top=")]
        files = [a for a in args[4:] if not a.startswith("top=")]
        return force_pairs(args[1], args[2], files, int(tops[0][4:]) if tops else 30)
    if args[:1] == ["force"] and len(args) == 4 and args[3] == "sched2=all":
        return force_sched_all(args[1], args[2], phase=2)
    if args[:1] == ["force"] and len(args) > 4 and ({"sched=all", "sched2=all"} & set(args[3:])):
        every = [a for a in args[3:] if a in ("sched=all", "sched2=all")]
        rest = force_args([a for a in args[3:] if a not in every])
        if len(every) != 1 or not rest or rest[3]:
            print("canon force: one sched=all or sched2=all, with fixed first=/local=/sched=/sched2= pins")
            return 1
        return force_sched_all(args[1], args[2], 2 if every[0] == "sched2=all" else 1, rest[:3])
    if args[:1] == ["force"] and len(args) >= 4 and ({"greg=all", "lreg=all"} & set(args[3:])):
        every = [a for a in args[3:] if a in ("greg=all", "lreg=all")]
        rest = force_args([a for a in args[3:] if a not in every]) if len(args) > 4 else (-1, -1, [], None)
        if len(every) != 1 or not rest or rest[3]:
            print("canon force: one greg=all or lreg=all, with fixed first=/local=/sched=/sched2=/lreg=/greg= pins")
            return 1
        return force_reg_all(args[1], args[2], every[0][0], rest[:3])
    if args[:1] == ["force"] and len(args) >= 4 and "sched=all" not in args[3:] and "sched2=all" not in args[3:] \
            and force_args(args[3:]):
        g, l, pins, every = force_args(args[3:])
        if every:
            return force_all(args[1], args[2], every == "local", (g, l, pins))
        return force_run(args[1], args[2], " ".join(args[3:]), g, l, pins)
    if args[:1] == ["force"] and len(args) == 4 and args[3] == "sched=all":
        return force_sched_all(args[1], args[2])
    if args[:1] == ["force"] and len(args) == 4 and args[3].startswith("sched="):
        pins = []
        for p in filter(None, ("" if args[3] == "sched=none" else args[3][6:]).split(",")):
            uid, _, value = p.partition(":")
            v = {"low": 1, "top": 0x7F000002}.get(value)
            if not uid.isdigit() or (v is None and not re.fullmatch(r"-?\d+", value)):
                print("canon force: sched=UID:VALUE[,UID:VALUE..] (VALUE a number, low or top), or sched=none")
                return 1
            pins.append((int(uid), v if v is not None else int(value)))
        return force_sched(args[1], args[2], pins)
    if args[:1] == ["force"] and len(args) == 4 and re.fullmatch(r"local=-?\d+", args[3]):
        return force_first(args[1], args[2], int(args[3].split("=")[1]), local=True)
    if args[:1] == ["force"] and len(args) == 4 and re.fullmatch(r"first=-?\d+", args[3]):
        return force_first(args[1], args[2], int(args[3].split("=")[1]))
    if args[:1] == ["force"] and len(args) >= 4:
        pins = [] if args[3:] == ["none"] else [tuple(a.split("=", 1)) for a in args[3:]]
        if any(len(p) != 2 for p in pins):
            print("canon force: each pin is VAR=REG")
            return 1
        return force(args[1], args[2], pins)
    if args[:1] == ["idiom"] and 3 <= len(args) <= 5:
        rest = args[3:]
        idx = next((a for a in rest if re.fullmatch(r"\d+(?:,\d+)*", a)), None)
        index = None if idx is None else ([int(x) for x in idx.split(",")] if "," in idx else int(idx))
        return idiom(args[1], args[2], index, strict="strict" in rest)
    if args[:1] == ["sweep"] and len(args) == 6 and args[3] == "pick":
        return sweep(args[1], args[2], pick=(args[4], args[5]))
    if args[:1] == ["sweep"] and len(args) >= 3:
        opt = dict(zip(args[3::2], args[4::2]))
        return sweep(args[1], args[2], int(opt.get("-j", 3)), int(opt.get("--top", 15)))
    if args[:1] == ["dead"] and len(args) in (5, 7):
        return wraps(args[1], args[2], int(args[6]) if len(args) == 7 else 2, (args[3], args[4]))
    if args[:1] == ["wraps"] and len(args) in (3, 5):
        return wraps(args[1], args[2], int(args[4]) if len(args) == 5 else 2)
    if args[:1] == ["noif0"] and len(args) == 2:
        try:
            with open(args[1], newline="") as f:
                text = without_if0(f.read())
        except ValueError as e:
            print(f"canon noif0: {args[1]}: {e}")
            return 1
        with open(args[1], "w", newline="") as f:
            f.write(text)
        return 0
    if args[:1] == ["dropinclude"] and len(args) == 2:
        pat, gone = re.compile(r'^#include "' + re.escape(args[1]) + r'"[^\n]*\n', re.M), 0
        for d in ("src", "include"):
            for n in sorted(os.listdir(os.path.join(ROOT, d))):
                path = os.path.join(ROOT, d, n)
                if n.endswith((".c", ".cpp", ".h")):
                    with open(path, newline="") as f:
                        text = f.read()
                    out, k = pat.subn("", text)
                    if k:
                        gone += k
                        with open(path, "w", newline="") as f:
                            f.write(out)
        print(f"canon dropinclude: {gone} lines gone")
        return 0
    if args[:1] == ["snverify"] and len(args) >= 2:
        os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
        files = []
        for a in args[1:]:  # @LIST: one C file per line; all: every file SN64 builds
            if a.startswith("@"):
                with open(a[1:]) as f:
                    files += [x.strip() for x in f if x.strip()]
            elif a == "all":
                files += ["src/" + n for n in sorted(os.listdir(os.path.join(ROOT, "src")))
                          if n.endswith(C_EXT) and toolchain_for(stem_of(n))["snfix"]]
            else:
                files.append(a)

        def one(cfile):
            work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
            try:
                a, b, diff = snverify(cfile, work)
                same = not diff and len(a) == len(b)
                return same, len(a), f"{cfile}: asn64 {len(a)} words, reproduction {len(b)}: " + (
                    "SAME" if same else f"DIFFER at {diff[:8]}")
            except Exception as e:
                return False, 0, f"{cfile}: ERROR {str(e)[:300]}"
            finally:
                if os.environ.get("RE2_KEEP"):  # build/sv/<file>/ keeps both sides for objdump
                    keep = os.path.join(ROOT, "build", "sv", os.path.splitext(os.path.basename(cfile))[0])
                    shutil.rmtree(keep, ignore_errors=True)
                    shutil.copytree(work, keep)
                shutil.rmtree(work, ignore_errors=True)
        import concurrent.futures
        with concurrent.futures.ThreadPoolExecutor(6) as pool:
            res = list(pool.map(one, files))
        for same, _, line in res:
            if not same or len(files) < 20:
                print(line)
        bad = sum(not x[0] for x in res)
        print(f"canon snverify: {len(res) - bad} of {len(res)} files the same as asn64's, {sum(x[1] for x in res if x[0]):,} words")
        return 1 if bad else 0
    if args[:1] == ["compile"] and len(args) == 4 and args[2] == "-o":
        err = compile_c(args[1], args[3])
        if err:
            sys.stderr.write(err)
            return 1
        return 0
    if args[:1] == ["permuter"] and len(args) == 3:
        permuter_dir(args[1], args[2])
        return 0
    if args[:1] == ["apply"] and len(args) >= 3:
        os.makedirs(os.path.join(ROOT, "build", "src"), exist_ok=True)
        for piece in args[2:]:
            a, b = apply(args[1], piece)
            print(f"canon apply: {piece}: {a} functions in C, {b} put back (declarations clash)")
        return 0
    if args[:1] == ["twinapply"] and len(args) == 4:
        for twin, status, detail in twinapply(args[1], args[2], args[3]):
            print(f"{twin}: {status} {detail}".rstrip())
        return 0
    if args[:2] == ["twins", "templates"]:
        text = ""
        for n in os.listdir(os.path.join(ROOT, "src")):
            if n.endswith(C_EXT):
                with open(os.path.join(ROOT, "src", n)) as f:
                    text += f.read()
        asm = set(re.findall(r'INCLUDE_ASM\("([^"]+)", (\w+)\)', text))
        folder = {fn: d.split("/")[-1] for d, fn in asm}
        rows = []
        for g in twins():
            if all(f in folder for f in g):  # no member in C yet
                sizes = {f: (function_info(sfile_of(f)) or (0, 0))[1] for f in g}
                rep = min(g, key=lambda f: sizes[f])
                rows.append((len(g), sum(sizes.values()), rep, folder[rep], sizes[rep]))
        rows.sort(key=lambda r: (-r[0], -r[1]))
        print(f"canon twins templates: {len(rows)} groups with no member in C, {sum(r[0] for r in rows)} functions")
        for n, total, rep, d, s in rows:
            print(f"  {n:>3} functions, {total:>6} bytes: match {rep} ({d}, 0x{s:X})")
        return 0
    if args[:2] == ["twins", "all"] and len(args) == 3:
        outdir = args[2]
        src = {}
        for n in sorted(os.listdir(os.path.join(ROOT, "src"))):
            if n.endswith(C_EXT):
                with open(os.path.join(ROOT, "src", n)) as f:
                    src[n] = f.read()
        asm = set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)', "\n".join(src.values())))
        where = {}
        for n, text in src.items():
            for fn, block in c_blocks(text).items():
                where.setdefault(fn, (n, block))
        tally = {}
        for g in twins():
            targets = [f for f in g if f in asm]
            donor = next((f for f in g if f not in asm and f in where), None)
            if not targets or not donor:
                continue
            n, block = where[donor]
            incl = "\n".join(ln for ln in src[n].split("\n") if ln.startswith("#include"))
            tmp = os.path.join(ROOT, "build", "t", "twin_donor.c")
            os.makedirs(os.path.dirname(tmp), exist_ok=True)
            with open(tmp, "w", newline="\n") as f:
                f.write(incl + "\n\n" + block.strip("\n") + "\n")
            for twin, status, detail in twinapply(donor, tmp, outdir, only=set(targets), group=g):
                tally[status] = tally.get(status, 0) + 1
                if status != "MATCH":
                    print(f"{twin} (from {donor}): {status} {detail}".rstrip()[:160])
        print(f"canon twins all: {tally}; drafts in {outdir}")
        return 0
    if args[:1] == ["twins"]:
        gs = twins()
        if args[1:] == ["groups"]:
            for g in sorted(gs, key=lambda g: g[0]):
                print(" ".join(sorted(g)))
            return 0
        if len(args) == 2:
            for g in gs:
                if args[1] in g:
                    print(" ".join(g))
            return 0
        # what is still asm: every INCLUDE_ASM in src (a group of matched functions gives nothing)
        asm = set()
        for n in os.listdir(os.path.join(ROOT, "src")):
            if n.endswith(C_EXT):
                with open(os.path.join(ROOT, "src", n)) as f:
                    asm |= set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)', f.read()))
        open_ = [g for g in gs if any(x in asm for x in g) and any(x not in asm for x in g)]
        all_asm = sorted((g for g in gs if all(x in asm for x in g)), key=len, reverse=True)
        print(f"canon twins: {len(gs)} groups hold {sum(len(g) for g in gs)} functions")
        print(f"  {sum(sum(x in asm for x in g) for g in open_)} asm functions have a matched twin "
              f"(twinapply), in {len(open_)} groups:")
        for g in open_:
            print("    " + " ".join(f"{x}{'*' if x in asm else ''}" for x in g))
        print(f"  {len(all_asm)} groups are all asm: matching one of each gives "
              f"{sum(len(g) - 1 for g in all_asm)} more")
        for g in all_asm[:15]:
            print(f"    {len(g):>3}  {' '.join(g[:6])}{' ...' if len(g) > 6 else ''}")
        return 0
    if args[:1] == ["worktree"] and len(args) == 2:
        worktree(args[1])
        return 0
    if args[:1] == ["worktree-sub"] and len(args) == 2:
        worktree_sub(args[1])
        return 0
    if args[:1] == ["worktree-remove"] and len(args) == 2:
        worktree_remove(args[1])
        return 0
    if args[:1] == ["same"]:
        return same(args[1:])
    if args[:1] == ["vary"] and len(args) in (4, 5):
        return vary(args[1:])
    if args[:1] == ["cxx"]:
        return cxx_files(args[1:])
    if args[:1] == ["home"]:
        return home(args[1:])
    if args[:1] == ["bits"]:
        return bits(args[1:])
    if args[:1] == ["castout"]:
        return castout(args[1:])
    if args[:1] == ["fixasm"]:
        files, lines = fixasm()
        print(f"canon fixasm: {lines} branches out of their function written as .word, in {files} files")
        return 0
    if args[:1] == ["build"]:
        jobs = int(args[2]) if args[1:2] == ["-j"] else 3
        return build(jobs)
    if args[:1] == ["isolate"] and len(args) == 3:
        with open(args[2]) as f:
            sys.stdout.write(isolate(with_prelude(f.read()), args[1]))
        return 0
    if args[:1] == ["copyout"] and len(args) == 3:
        # the source file copied byte for byte
        dst = os.path.join(ROOT, args[2])
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(os.path.join(ROOT, args[1]), dst)
        print(f"canon copyout: {args[1]} -> {args[2]}")
        return 0
    if args[:1] == ["check"] and len(args) == 4:
        # check COPY FUNC DIR: the diff, then its verdict line
        copy, func = args[1], args[2]
        os.environ["RE2_DIFF"] = "1"
        with open(os.path.join(ROOT, copy)) as f:
            csrc = with_prelude(f.read())
        os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, words = check_source(func, csrc, sfile_of(func), work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        if status == "MATCH":
            print(f"{func}: MATCH")
            return 0
        if status == "ERROR":
            print(f"{func}: does not compile: {detail}")
            return 1
        m = re.search(r"(\d+) of \d+ words", detail)
        n = words or (int(m.group(1)) if m else 999)
        print(f"{func}: {n} differing lines ({detail})")
        return 1
    if args[:1] == ["check"] and len(args) == 3:
        func, cfile = args[1], args[2]
        with open(cfile) as f:
            csrc = with_prelude(f.read())
        os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
        work = tempfile.mkdtemp(prefix="canon_", dir=os.path.join(ROOT, "build"))
        try:
            status, detail, _ = check_source(func, csrc, sfile_of(func), work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
        print(f"{func}: {status} {detail}".rstrip())
        return 0 if status == "MATCH" else 1
    if args[:1] == ["m2c"]:
        jobs = 3
        segs = []
        rest = args[1:]
        while rest:
            a = rest.pop(0)
            if a == "-j":
                jobs = int(rest.pop(0))
            else:
                segs.append(a)
        base = os.path.join(ROOT, "asm", "nonmatchings")
        if segs and segs[0].startswith("@"):  # @LIST: function names, one per line
            with open(segs[0][1:]) as f:
                files = [sfile_of(x.strip()) for x in f if x.strip()]
        else:
            segs = segs or sorted(os.listdir(base))
            files = [os.path.join(base, s, n) for s in segs for n in sorted(os.listdir(os.path.join(base, s)))
                     if n.endswith(".s")]
        outname = os.environ.get("RE2_M2C_OUT", "m2c")
        os.makedirs(os.path.join(ROOT, "build", outname), exist_ok=True)
        res_path = os.path.join(ROOT, "build", outname, "results.tsv")
        counts = {}
        with ThreadPoolExecutor(jobs) as pool, open(res_path, "w", newline="\n") as res:
            for r in pool.map(m2c_one, files):
                if r is None:
                    continue
                func, status, detail = r
                counts[status] = counts.get(status, 0) + 1
                res.write(f"{func}\t{status}\t{detail}\n")
                res.flush()
        total = sum(counts.values())
        print(f"canon m2c: {total} functions: " + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())))
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main())
