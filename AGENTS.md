# Fate/Extra CCC decompilation: guide for contributors and coding agents

Byte-matching decompilation of Fate/Extra CCC (PSP, Japanese, NPJH50505), aiming at a PC port. Every
function is rewritten in C/C++ that compiles to exactly the original instructions. This file is the
short version; read docs/MATCHING.md (workflow, tools, the full list of compiler patterns) and
docs/NOTES.md (findings per session) before the first function. The game code is fully matched; the current work is making it
readable, described in docs/READABILITY.md.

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
- Commit only verified matches: the function's bytes are identical and `python3 tools/build.py` prints OK.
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

## The port
- `port/` builds the same sources for other machines; read port/README.md first and port/ROADMAP.md for what is planned. Code there is normal C and C++ without matching rules.
- `CCC_PORT` is only defined in the port. Use it in `src/` where the original code cannot work elsewhere, and keep the PSP side as it was.
- Virtual functions, method pointers and constructors with an original name go through the macros of `include/game/dispatch.h`.

## Working together
- Claim an address range (or a list of functions) with the owner before starting, so two people never
  draft the same function. Use your own `BT_ID` and your own accumulation folder.
- Hand in matches as commits or pull requests that contain only the new `src/` files, the
  symbols/matches.tsv lines and any new headers. Regenerate the progress pictures and docs/REMAINING.md
  (`python3 tools/progress.py --readme`, `python3 tools/remaining.py`) or leave them to the owner.
- Report near misses (function, diff count, what is left) instead of committing them; they are good
  permuter jobs.

## Everyday loop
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
