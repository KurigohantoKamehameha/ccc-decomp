# Fate/Extra CCC decompilation: guide for contributors and coding agents

Byte-matching decompilation of Fate/Extra CCC (PSP, Japanese, NPJH50505) and a native port made from the same sources. Every function is
C/C++ that compiles to exactly the original instructions.

**Where it stands (January 2027):** the game's own code is fully matched and made readable. The port plays the whole game on Windows and Linux,
32 and 64 bit, and on Macs with Apple processors, in Japanese, English and Chinese. Nearly all current work is in `port/`.

**Read first**, depending on the work:

| Work | Read |
|---|---|
| The port, a new platform | "How the port is built" and "Working on the port" below, then port/README.md and port/ROADMAP.md |
| Making code readable | docs/READABILITY.md, docs/NAMING.md, docs/ENGINE.md |
| Matching | docs/MATCHING.md (workflow, tools, compiler patterns), docs/NOTES.md (findings per session) |

## Rules
- Comments in C/C++ code are short `//` lines that say why, not what: at most 100 characters and two lines in a row, no block
  comments, no commented-out code. Most functions need none. tools/guard.py enforces this, and also rejects inline asm outside
  src/vfpu/, raw `.word`/`.byte` data and the word "alloc" in game-code names (allocators are
  Mem_New / Heap_NewOrFail; the one exception is Sony's own sceMpegMallocAvcEsBuf). A function that only matches with any of these is not a match.
- Never commit game data, ISOs, EBOOTs, generated asm, compilers, Sony SDK files, SN Systems docs or
  anything copied from other decomp repos. Licence is GPL-3.0. Ideas from other projects are fine,
  copied code is not. Exception: tools (not game code) under CC0 or another GPL-compatible licence may
  be copied into tools/ with a note naming the source repo, commit and licence.
- The JP original and the English patch stay separate.
- Do not bypass Cloudflare or other bot protection.
- Commit changes in `src/` and `include/` only when the bytes are still identical: `python3 tools/verify_changed.py` reports 0 problems and
  `python3 tools/build.py` prints OK. `build.py` alone does not compile C files. `python3 tools/guard.py` has to report 0 problems as well.
- `git pull --rebase` before every push (the owner also edits on GitHub).
- Do not add a "Style" section to the README.

## Setup
Needs Python 3, `mips-linux-gnu` binutils, wibo, the SNC compiler (not distributed here) and your own
decrypted JP EBOOT. Follow the Setup section of docs/TOOLS.md, copy tools/sncenv.example.sh to your own
file, fill in the paths and point `CCC_SNCENV` at it. `python3 tools/build.py` must print OK before you
start.

## Compiler
SN Systems pspsnc 1.2.7503.0 (ProDG for PSP 1.4.1) through wibo. Game code uses one of three flag sets:
`-O2` (C), `-O2 CPP` (compile as .cpp) and `-O2 -Xc=cp` (old C++ dialect); symbols/matches.tsv records
which one each source uses. Some functions with
loops only match with `-O3`, and every `-O2` match tested also matches with `-O3`, so try it on stuck ones
(`//== NAME O3` in bt.py, see docs/MATCHING.md). CRI middleware uses GCC 3.3.3. decomp.me has the same SNC
(`pspsnc_1.2.7503.0`) for sharing scratches.

## Layout of the game code
- `src/<folder>/<Module>.cpp` holds the functions of a module in address order; `symbols/folders.tsv` says which function belongs where.
  A function that only matches alone has its own file in the same folder. Edit a function where it is and run `python3 tools/verify_changed.py`.
- Everything in a file shares its declarations. Private types and helpers are often named after their function (`FindNearestView`), because
  another function had one with the same name.
- `symbols/matches.tsv` has one line per function, so a file can have many lines.

## How the port is built
It is not an emulator and not a translation of machine code. The same sources in `src/` are compiled for the new machine, and `port/` provides
what the PSP provided:

1. **The game's code** (`src/`, `include/`) is shared. Where the original cannot work elsewhere, `#ifdef CCC_PORT` has another version; the PSP
   side stays as it was. In `port/` ordinary C and C++ is fine, there are no matching rules.
2. **The PSP's system calls** (`port/psp/`) are written again: threads, files, sound mixing, and the display lists of the graphics chip. All 170 of
   them are listed in `psp/imports.txt`. The sound, graphics and CRI libraries of the game are in `src/` and run as they are.
3. **The machine** (`port/platform/<name>/`) is hidden behind `platform.h`: window, input, sound output, files, threads. `sdl` serves Windows,
   Linux and macOS, `null` does nothing and is for tests and as a start for new platforms. Only these folders may use system or library headers.
4. **Data.** No data of the game is in the program. The installer copies the game's files from the player's disc image, and `psp/game_data.c`
   fills the tables and texts of the original executable into the program at every start, with its relocation table for the pointers.
5. **Picture.** `psp/ge.c` reads the display lists and `psp/vertex.c` the vertices. Then `psp/raster.c` draws exactly and slowly, or
   `psp/hardware.c` hands over to the graphics card through a small interface (`platform/graphics.h`: Vulkan, Direct3D 12, Metal, OpenGL).
   `psp/motion.c` makes the pictures between the game's 30 per second.
6. **What the compilers differ in** is in `port/compat/` and the macros of `include/game/dispatch.h`. Virtual functions, method pointers and
   constructors with an original name always go through those macros. The vector unit's code is translated to C at build time.

Things that decide whether something works:

- **One thread at a time.** The PSP has one processor and the game relies on it. `psp/kernel.c` switches threads only inside system calls.
  Window functions belong to the program's first thread, the game runs in others.
- **Pointers have 4 bytes in the game's memory**, also in 64-bit programs, because files and sizes depend on it: `REF(T)` in structures, `Addr`
  for a number that holds a pointer, `AS_POINTER(number)` for the way back. What the game keeps the address of comes from
  `Platform_NewLowMemory`. On macOS the 4 bytes count from 4 GB.
- **Declarations must agree with the function.** Many files declare functions themselves. The PSP forgives wrong sizes, other processors do not.
  `tools/check_calls.py` and `tools/check_stack_calls.py` in `port/` find them.
- **Byte order.** Port code puts numbers in files together from bytes. The game's own code and files are little-endian (see below).

## Working on the port
1. Look into port/ROADMAP.md and claim a part with the owner. **Features and options that are not listed there need the owner's yes first.**
2. Build a test version, for example `cd port && cmake --preset linux-x64-test && cmake --build --preset linux-x64-test`. It has no window and its
   own clock, so a run is always the same and as fast as the machine allows. It needs an installed game (`--install game.iso`), never in the repo.
3. Test with the same run before and after: `--frames N`, `--press FRAME:BUTTONS`, `--pictures N`, `--area FRAME:AREA:ENTRANCE`. The last line
   counts frames, draw commands and vertices. It should be the same on every system and with 32 and 64 bits; a difference is a bug.
4. Before a commit: no compiler warnings, a 32-bit and a 64-bit build, `port/tools/check_portable.py` with 0 places, and the checks for `src/` above
   if it changed. Everything the null platform lacks breaks the test builds, so add new functions there too.
5. GitHub builds all systems with every push, and tests window and graphics on Macs without the game. **No game data on GitHub's machines.**
   Releases, tags `port-*` and `port/newest.txt` are the owner's.

Say what was tested and what was not. A system nobody has tried with the game is not "supported".

### Big-endian machines (PS3, Wii and others)
Taken by lepoissonauchocolat (January 2027). It has to stay out of the way of the PC and PSP builds. Starting points:

- The preset `linux-ppc-test` (`cmake/linux-ppc.cmake`) is for 32-bit big-endian PowerPC Linux, to run in QEMU. It is not built with every
  change, so check first that it still compiles. It needs `g++-powerpc-linux-gnu`
  and `qemu-user`. Getting a run with the same last line as `linux-x86-test` is the first goal, long before a console.
- Affected are the numbers in the executable's tables (`psp/game_data.c`), in every file of the game (models, animations, textures, layouts, scripts,
  packs, sound banks), the CRI file system in `src/cri/`, and saves, which are the game's memory as it is and have to stay exchangeable.
- `ge.c`, `vertex.c`, `texture.c` and `raster.c` read numbers straight from game memory. `check_portable.py BUILD --bytes` lists such places in the
  port's own code. The game's code has more: wherever a word is read as bytes or halves, or a structure is laid over a file.
- The owner works in the same files: ask before changing those four, file loading (`src/system/`, `psp/files.c`, `psp/mods.c`) or `psp/address.h`.
- A console needs its own folder in `platform/` and a renderer behind `platform/graphics.h`. Console SDKs follow the same rule as Sony's: nothing of
  them in this repository.

## Working together
- Claim a part of the roadmap, a folder or a list of functions with the owner before starting, so that two people never do the same work.
- Pull often and push small commits. Both sides change the same sources, and a large change that waits for days is hard to merge.
- When matching, use your own `BT_ID` and your own accumulation folder. Hand in only the new `src/` files, the
  symbols/matches.tsv lines and any new headers. Regenerate the progress pictures and docs/REMAINING.md
  (`python3 tools/progress.py --readme`, `python3 tools/remaining.py`) or leave them to the owner.
- Report near misses (function, diff count, what is left) instead of committing them; they are good
  permuter jobs.

## Matching a function
1. Pick work: docs/REMAINING.md (smallest first), docs/FAMILIES.md and docs/SIMILAR.md (look-alikes of
   matched code; `tools/fromtemplate.py` copies a template).
2. Facts before writing: `python3 tools/pipeline/asmfacts.py NAME` (real signature, call arguments,
   field types, stack locals, jump-table order). `python3 tools/show.py NAME` prints the target asm.
   Shared types: `python3 tools/m2ctx.py` writes build/ctx.h (all headers) and build/ctx.m2c.h (for
   `m2c --context`); draft against these types instead of private struct copies.
3. Test: `BT_ID=<n> BT_ACC=<dir> python3 tools/bt.py FILE`. Sections start with `//== NAME`,
   `//== NAME CPP` or `//== NAME XC`; `<<<a|||b>>>` expands to variants.
4. Near misses: `tools/pipeline/climb.py FILE` (rewrites only the cases that still differ, using the
   patterns below, and keeps whatever scores better), `tools/pipeline/variants.py`,
   `tools/sdiff.py NAME FILE C|CPP --all`, the permuter (`tools/snperm.py`, see docs/TOOLS.md).
   For register or spill differences, `tools/pipeline/sncra.py NAME FILE CPP` prints the allocator's own
   priorities and choices for our build.
5. Save and verify: `python3 tools/collect.py <dir>`, then `python3 tools/build.py` (must print OK).
6. Stop rule: when only s-register numbers differ after two or three rounds, log it and move on.

## Findings that decide most matches
For matching, and for not breaking a match while making code readable.
The full list with examples is in docs/MATCHING.md ("Patterns that matter with this compiler").
These are the ones that come up again and again.

Language and shape
- Try C and C++. Many game functions only match as CPP; `p = Mem_New(n); if (p) Ctor(p);` is
  `new T` with an inline `operator new` calling Mem_New.
- Early `return` versus a result variable, braces around a single `return`, and the order of if/else
  branches all change block layout. The first branch in the source is usually the fall-through, so when
  the target tests the opposite condition, swap the branches.
- A switch on a small range compiles to a compare chain: the first case in the source is the
  fall-through and the others are tested in source order. Jump-table case bodies follow source order.
- `default: break;` written last moves the code after a switch to the end of the function.
- Inline helpers are real tools: an early-return inline `bool` helper masks only the compare path, a
  `bool` setter keeps a redundant `and ~bit` before `or bit`, and locals of an inlined helper are placed
  at the end of the stack frame.

Registers and scheduling
- Saved registers follow the order in which locals are first defined. A dead early assignment
  (`gs = 0;` before the real one) gives a variable an earlier register without moving its computation.
- Argument registers of short-lived locals follow declaration order.
- An unused `T *pt = &t;` keeps a struct in memory: its fields are then stored and reloaded as in the
  target instead of being forwarded.
- `ori rX, zero, 0` instead of `move rX, zero` means the constant came through a variable.
- Reading an operand into a local before a store, or reading the offset before the base
  (`int off = s->pc[2]; p = s->base + off;`), fixes most load-order differences.
- Very large functions hit SNC's inline budget; priorities are global there, and one extra or missing
  use of a long-lived value can move its register everywhere.

Types
- Copies through `lwc1; mfc1; sw` are struct assignments of float structs; a 4th word copied with
  `lw/sw` is an int member, with `lwc1` a float member.
- Vectors and matrices on the stack are `struct __attribute__((aligned(16)))`.
- A zeroed vector written through a temporary (`P z; z.x = z.y = z.z = 0; dst = z;`) produces the
  stack stores and the copy with an uninitialised w that the original has.
- Signed versus unsigned fields show up as `lh/lhu`, `lb/lbu` and `sra/srl`; take the type from the asm.

Script ops (`ScriptOp_*`)
- Operands come from `Script_ReadOpOperand(s, pc, &a)` and friends, then `*a`; the result is
  `s->res`/`s->res2`, and `s->pc` advances.
- Whether there is an `int *pc = s->pc;` local decides the register of the dispatch pointer. With no
  local (`s->pc += 2; return s->pc;`) it stays in v0. With one function-scope `pc` shared by the dispatch,
  the first operand read of each case and the string skips, it lands in a saved register.
- `s->res2 = cond ? (s->res = 1) : (s->res = 0);` is the merged result store; storing a null pointer
  result directly (`if (t) {...} s->res = (int)t;`) gives the `sw s1` form.
- String skips measure through a `char *` alias of pc (`union { int *pc; char *str; }`) when the target
  reloads `s->pc` before `strlen`.
