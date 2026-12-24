# SN64 notes: what made this game's functions match

Notes for anyone matching a game built with SN Systems' N64 compiler (SN64: `cc1n64`, "GNU C 2.8.1 SN32", and `cc1pln64` for C++),
at `-O2 -G0`. Most of it holds for any GCC 2.8.1. Each rule was measured on this game: a changed line, the function compiled again, and the
result compared with the original's instructions. Where a rule names a function, you can read the C that came out of it there.

Where a rule names a pass (`sched.c`, `loop.c`, `local-alloc.c`), it was read in GCC 2.8.1's own source, which is worth having open.

**The order that works.** Fix the types, the symbols and the prototypes around a function first, then measure it again, and only then look
for a trick. `map_hint_draw` was 41 words off, with four notes about delay slots, and matched by itself once some loose symbols became fields of
the struct they belong to.

## 1. Types and symbols: look here first

1. **A symbol inside a struct or an array is not an object of its own.** A store to an array's element is "in a struct" for `sched.c`, a
   lone global's is not, and that decides which loads may move past it.
2. **`G.field`, not `g->field`.** For a field past the first 32 KB of a struct, `G.field` compiles to a long address (`lui`, `addu`, `%lo`), while
   `*(T *)&G.field` or a cast pointer gives one `%lo(G + offset)`. An address of `G.` that has to live across a call is built again at each use.
3. **A flattened struct hides everything.** Four hit boxes are `Atd[4]`, not some fifty fields; write `for (i...) pEm->Atd[i].Ofs_x`.
4. **Four state bytes are set as one word:** `*(s32 *)&pEm->Routine_0 = 0x01000000;`. A word store over smaller fields is the authors'
   cast. A word compare is not (rule 10).
5. **A callee's wrong parameter count, width or return type looks like a register problem.** Check the prototype first. Setting the widths of
   every parameter and return across the game removed about 1,300 casts. `s16 Add_dir` with a `u16` distance gives `Goto01_ck` and `Goto_pro`
   in plain C.
6. **A callee's return width** decides whether the result's first life survives common-subexpression elimination.
7. **A wide parameter ahead of narrow ones moves the whole entry block.** The compiler keeps parameter copies in place only while they
   form an unbroken run, so `(s32 note, u8 midi, u8 set)` lets the scheduler move them. `do_voice_portamento` needed `u8 note`, nothing else.
8. **An argument written `(u16) (x | 0x200)` means the parameter is `u16`.** Old-style (K&R) definitions in a draft are usually a wrong
   prototype, not the original's style.
9. **The same fields in several structs at different places are one struct inside each.** Putting it in shows the wrong types at once, because
   every user has to agree.

## 2. What the front end folds together

10. **Two tests of neighbouring members that share an aligned word or halfword become one wide read.** `a->x == 4 && a->y == 9` is one word compare,
    `(x & 0x100) || (x & 0x200)` is one `& 0x300`, `Kx == 9 && Ky == 1` is `lhu` against `0x901`. When a draft shows a wide read with a mask, try two
    plain tests before a cast.
11. `x-- == 0` folds to `--x == -1`, and `while (n--)` the same way. In C++ this is so for every integer; in C not for one declared `s32`, which is
    tested first and then counted down. Where a C++ file tests first and then counts down, the source was `u32 n; while (n-- > 0)`.
12. `x *= -1` and `x = -x` differ on narrow types. `-(a - b)` folds to `b - a`. `x << 1`, `x * 2` and `x + x` do not always give the same code: from
    one `s16` to another, `x * 2` reads with `lh`, the other two with `lhu`.
13. `&p[n] + n` and `&p[n * 2]` differ, and so do `(*(s->arr + i))[j]`, `s->arr[i][j]` and `arr[i + k]`. Most flat tables were really
    `[][18][2]` or the like.
14. **A sum with a constant is regrouped:** `(a + 37) + b` becomes `a + (b + 37)`, and the other way round. So where the game adds the
    constant to the second part first, the source wrote it with the first part (`Mess_disp` in `src/mem_card.cpp`).
15. A narrow test followed by a wide use (`x & 1`, then `x / 2`) reads the field twice, with no `volatile`. So does `id == 0xE || id == 0xF` with a
    use of `id` after it: the two tests become one range test, and the use reads the field again.
16. **One field copied to three places**, `q[1].x = q[0].x; q[2].x = q[0].x; q[3].x = q[0].x;`, is one load and two register copies. `addu vX, vY,
    zero` is often the field read again.
17. **A string in .rodata that no code uses** is a call behind a test the compiler found never true, such as an unsigned number below 0. Checking
    one function cannot show it; the full build can, because the file's .rodata comes out short.
18. A range test late in an `&&` chain needs its own parentheses to fold into one unsigned compare. Behind another test, `a && id != 0xC && id != 0xD`
    stays two tests and `a && (id != 0xC && id != 0xD)` becomes one. Alone, the pair becomes one compare in either form (`Card_mess_make`).

## 3. Locals

19. **Invent no local.** Read the field again instead: a reread at a `case` label is the source's, because elimination stops at a label. A local
    that only a decompiler's draft has is usually its residue. 228 of them went from this game in one go.
20. **A default written first and then again** replaces most dead tests: `Timer1 = 150; if (Life > 100) Timer1 = 150;`. Authors repeat
    statements.
21. An extra wide local between two `u16`s adds an instruction inside the loop. The sign: the game reloads with `lhu` into a spill register and
    adds, yours loads straight into the result (`prim_draw_poly_ft4`).
22. **Two loops with a walker of the same name each had their own**, in a block of its own. One shared walker swaps registers in the
    second loop (`Game_loop`).
23. **A `char[]` local is rounded up to 8 bytes in the frame**, so the next spill slot's place gives the array's size to within 8 bytes.
24. **Frame space nothing uses is a local that was declared and never used.**
25. A temporary used in two places is set more than once, and the scheduler gives its "set once" priority only to a value with one set.
    Sharing or splitting a temporary moves a load.
26. A pointer that steps through itself, `p = q + 1; p = ALIGN(p);`, counts two more uses than the same thing in one expression.
27. A table's address in a statement of its own is made before the index is shifted; inside the indexing expression it comes after
    (`snd_seq_run_sections`).
28. A pointer that seems to sit in two registers is an array read by its own name each time: `gSndHwVoices[i].frame_pos`, `gSndHwVoices[i].pos` and so
    on (`snd_hw_save_voice_positions`).

## 4. The scheduler

29. **A load into a value that is set once gets top priority** (`sched.c`, `adjust_priority`): it is placed as late as it can be. A local set
    twice is exempt.
30. **When two loads stand in an order neither scheduling pass can give (one runs before the registers are chosen, one after), a block ended between
    them.** The usual cause is a test whose two arms compiled to the same code: `jump.c` removes the branch after the second scheduling pass, and only
    the test's loads are left (`Check_cursol_distance`).
31. A loop's end note is a wall for the scheduler, and loop depth multiplies the count of uses. A `do { } while (0)` that makes a function match
    stands for something: a macro, a repeated statement, or rule 30.
32. **Is a `do { } while (0)` a macro? That can be tested.** A macro has to fit every place it is used, so put it round every call of the name at once
    and compile. Most candidates break another caller.
33. Below a chain of constants, the second scheduling pass lets other stores sink but keeps their order, so zero stores may stand before the
    constant stores in the source (`Em2b_Init`).
34. A repeated statement in an else arm stops elimination and disappears in the delay-slot pass (`reorg.c`), the last one (`St_exit`). A tail several
    cases share was written in every case; the compiler merges them.
35. `case 2: return;` keeps an arm of its own, `case 2: break;` is merged with the default (`Em26_dm00`). Case bodies that stand out of
    numeric order are two cases with the same body, written apart (`Plc_neck`).

## 5. What decides a register

36. **Across blocks** (`global.c`): `floor(log2(uses)) * uses * 10000 / life`. A use inside a loop counts double. On a tie the variable declared
    first wins.
37. **Inside a block** (`local-alloc.c`): `floor(log2(uses)) * uses / life`, the life counted in half instructions; ties go to the first one born.
    With exactly three candidates the comparison is wrong in the compiler itself, so a third one born in the block can change the winner.
38. A value set once to a constant or a symbol's address counts its life twice in rule 36's sum, not in rule 37's. So does a parameter that is not
    converted on entry, because it has a place on the stack. A copy of it does not, so a `void *` parameter copied into a typed local gives the local
    twice the parameter's priority.
39. `loop.c` moves an instruction out of a loop when `threshold * savings * life` reaches the loop's instruction count, so one added or lost
    instruction flips it. The count doubles at each register that was already moved out of an inner loop, and the threshold falls by 3 with each
    instruction moved.
40. `p++` to reach the next element adds uses that are later folded away: a natural way for one pointer to outrank another.
41. `a = b = c = base; b += 8;` gives each variable extra uses and keeps them from being folded into one base.
42. Turning a sign inside the arms, `if (h > 0) { h = -h; h += 2 * w; } else { h = -(2 * w) - h; }`, mentions `h` once more (`hosei_x` and `hosei_z`
    in `Oba_ck_hit`). Where a draft adds in one arm and subtracts in the other, try the sign in the expression: `a + (d < 0 ? -W : W) - b`
    (`Oma_ck_oba`: 90 lines became 24).
43. **The method:** compile both forms, the one that matches with a contrivance and the plain one, put the two tables of values side by side
    (`canon.py trace` prints them), and name the one decision that differs. Then look for ordinary code that turns it. Trying forms before the
    decision is known goes in circles.

## 6. Loops

44. Most label-and-goto loops in a draft are plain `do while` or `for` loops.
45. A walker (`p++`) is usually a draft's: write `array[j]` in a `for`. `[i - 1]` in `do { ... } while (--i != 0)` on a table by its own name is not
    turned into a walker.
46. **In C++, a `for` or `while` loop whose body holds a block of its own** (a declaration, or an inlined call) is not turned round, so its test stays
    at the top. This is a sign of C++ too: C turns the same loop round (`voiceAllocate`). In C it happens only to a `for (;;)` whose exit test comes
    after a declaration.
47. An index that starts at 1 into one table beside `other[i - 1]` means the first table's start is one row off.

## 7. Small forms

48. A lone load with no use is a value stored back onto itself.
49. A constant loaded before a variable's `lui` is an int parameter of a small inline setter.
50. Two local structs with the same words, or arrays of them, share one copy in .rodata only when their types are the same. Two flat arrays of numbers
    share it when the size and the elements' width are the same.
51. `x = c ? 1 : -1`, `x += c ? r : -r` and `flags |= c ? 0x4A : 0` replace two-armed ifs.
52. In C++, `M.m = gIdentityRotation` copies a whole array that is a struct's member. C refuses it.
53. A single flag bit: `x = (u16) (flags & 0x20) >> 5` (`Em10_die02`).
54. `volatile` in a draft is a guess until something proves it. In this game about forty objects keep one: most are written by another thread or the
    hardware, and for a few the bytes show a repeated read or store (`gVoiceTableSelected`).
55. `li` of the first argument after all the register saves: a barrier stands before the first call.

## 8. Is a file C or C++?

SN64 has both compilers, and a game can use both. This one does. A file's language is decided by its own bytes, never by which header it includes.

56. **Try this on day one:** look for a function nobody calls that walks an array and does nothing. That is a global constructor: what g++ writes for
    `Global G;` when the class has an empty constructor and an array of objects with one (`src/main.cpp`).
57. **Signs of C++:** a global constructor; a closing function that is passed `2` and tests `flags & 1` before it frees; `new` of an empty class
    asking for 1 byte; globals without a value packed into .data in the order they are first declared, an `extern` in a header included; a hidden
    true/false variable for a test; string tables in source order.
58. **Signs of C:** globals without a value as `.comm`, each in a word slot of .bss.
59. **Neither:** the file gives the same bytes both ways. Here such a file is C.
60. `if (A && B)` whose two sides both do something (a call, `--`, `=`, a volatile read) goes through a hidden variable in C++. Where the
    game has none, the source had two ifs. A draft's `hit = A || B; if (hit)` was the plain condition.
61. A small return type is not cut down on return in C++; `Rnd` says `return (u8) r;`.
62. `abs` is not built in for C++: it needs `__builtin_abs`.
63. In C++ the built-in `memcpy` copies in place only between typed pointers (`u8 *`); `void *` gives a call. C copies in place for both.
64. In C++ an unused `const` is dropped; `extern const char x[4] = "";` keeps it. C writes it out either way.

## 9. Where files begin and end

65. An object starts on 16 bytes and the functions of one file sit back to back. A function that starts elsewhere was compiled in the same file.
66. A static from a header that shows up twice in one object proves two originals.
67. A string or padding that no object explains belongs to the next object. `T x[0] = {};` leaves a label and nothing else.
68. `.lcomm` statics align to their size rounded up to a power of two, 16 at most.

## 10. Method

- Compare by shape (operations and registers, lined up), never by word count once a length differs.
- After any change to a type or a symbol, measure every unmatched function again.
- "The bytes need it" in a comment is a claim from the day it was written. Types have changed since: measure again before you believe it.
- `canon.py same` compares the compiler's output for the whole game with the last state that matched, in about 30 seconds. `canon.py vary` compiles
  many forms of one function at once. Between them an idea costs seconds, which matters more than any rule above.
