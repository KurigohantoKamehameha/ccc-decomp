# Matching guide (for any assistant or person)

Project: byte-matching decompilation of Fate/Extra CCC (PSP), run everything from the repo root.
Compiler: SN Systems pspsnc 1.2.7503.0 (run through wibo; the tools handle that).
Goal: write C/C++ that compiles to exactly the original instructions for functions in your slice.

## Hard rules
- Matches go to your own folder through the batch tester (BT_ACC); save them into src/ with
  `python3 tools/collect.py FOLDER` (dedupes, saves, verifies) or `python3 tools/save.py FOLDER`, check with `python3 tools/verify_changed.py`, then commit.
- Comments are rare, short `//` lines that say why (see "Comments" in [READABILITY.md](READABILITY.md)). Sleek code.
- Never use the word "alloc" in any name. Allocators are Mem_New / Heap_NewOrFail. The one exception is Sony's own sceMpegMallocAvcEsBuf.
- If several people or assistants work at once, give each a separate address range and BT_ID.
- Prefer real struct types with named fields (fXXX by offset when unknown) over pointer casts, but casts are
  fine when they match.

## The guard
`tools/guard.py` (also run by save.py and verify_changed.py) rejects raw `.word`/`.byte`… directives,
inline assembly outside src/vfpu/ and the one libgu file, long or block comments (stripped on save) and "alloc" in
game-code names. A match that only passes with any of those is not a match.

## Setup and tools
The SNC environment comes from a shell file like tools/sncenv.example.sh (WIBO, SNC_DIR, TMPDIR); point
CCC_SNCENV at yours. Remaining functions: `python3 tools/progress.py` and the `nonmatching` lines in asm/0.s.
- Show asm of a function:           python3 tools/show.py NAME   (or read asm/0.s from `glabel NAME`)
- Facts for a draft:                python3 tools/pipeline/asmfacts.py NAME   (real signature with float
  params, every call's argument registers, prototypes, field types per base pointer, globals used as struct
  bases, jump-table case order, C++ hints: new/ctor, local objects with destructors, virtual calls, temps,
  argument registers still unchanged from entry at a call (`[a0 still holds p0]`: the callee probably takes
  it), stack locals with their sizes and 16-byte alignment, from which local struct sizes follow)
- Near-miss variants:               BT_ID=7 BT_ACC=DIR python3 tools/pipeline/variants.py FILE --climb 5 [--loose]
  (readable edits: statement order, operand order, comparison forms, truth tests, braces, ++ forms, ternary,
  field/local signedness, a load moved into a local; hill-climbs from the best; C and C++; ~1 s per function;
  text before the first section is shared, C and CPP sections of one function climb separately)
- Climb a near miss automatically:  python3 tools/pipeline/climb.py FILE [--seconds N] [--workers K] [--out DIR]
  (FILE starts with `//== NAME [CPP|XC]`. Maps the differing instructions to switch cases through the jump
  table and only rewrites those cases: if/else swaps, statement and declaration swaps, dead early
  assignments, unused `&local`, truth-test forms, operand reads into locals, float reads in place, merged
  result stores, commutative swaps, declaration/initialiser splits, compound assignments, ternaries,
  renames. Scores with the same alignment as the side-by-side tools, keeps improvements, workers share
  their best; writes NAME.best.wK.txt and NAME.MATCH.wK.txt. Verify a MATCH with tools/bt.py.)
- Fix many drafts at once:           python3 tools/pipeline/draftfix.py drafts.json out_cands.py (m2c pointer
  offsets, dropped trailing call arguments, wrong load types; then score with tools/gccmatch.py)
- Clean a matching draft:            python3 tools/pipeline/draftclean.py IN.c NAME (struct fields from
  M2C_FIELD/Ghidra casts, plain C types, fake D_<small> symbols as constants); re-verify, then polish
- Check a Ghidra draft first:        python3 tools/pipeline/asmfacts.py --check drafts.json NAME...
  (lists dropped call arguments, wrong signatures and wrong field types before the first compile)
- Batch test sources:               BT_ID=<id> BT_ACC=<folder> python3 tools/bt.py FILE
  (best source per function: /tmp/bt_best<id>.json, merged over C/CPP/XC; BT_KEEP=FILE also keeps the best
  of every run in FILE, for scoring many drafts in the background. CPP sections with a template get
  extern "C" on their top-level functions instead of a wrapping block)
- Side-by-side diff for one source: tools/sdiff_snc.sh FUNC FILE [C|CPP|XC] [--all]   (FILE: .c/.cpp or a
  bt file, first alternative of each <<<>>>; * marks differing lines, 3 lines of context)

Batch file format (several functions per file; text before the first //== is shared by all):

    //== func_08812345            -> compiled as C with -O2
    //== func_08812345 CPP        -> compiled as C++ (.cpp, -O2); bodies are wrapped in extern "C" automatically
    //== func_08812345 XC         -> -O2 -Xc=cp (old C++ dialect)
    ...source...

The same name may appear in several sections (all are tried). Inside a body, <<<a|||b|||c>>> expands to
variants (cartesian product, max 256), e.g. `<<<int|||unsigned int>>> n;`. Output: "OK name" on match
(copied to your acc folder with a matches.tsv line), or "MISS name: vK N: ..." where N is the number of
differing instructions of the best variant K and the first differences are listed (want | got).

Headers usable via #include "game/xxx.h" (inlined automatically): save.h (g_Save, g_GameState), types.h,
task.h (Task base class; C++ TASK_BEGIN), battle.h (Battle, BattleSide, BattleUnit, inline Battle_UnitAt),
layout.h (Layout, Layout_PlayMotion), actor.h (Actor), pad.h (g_Pad), script.h and one
`<module>_funcs.h` per module with its prototypes. Read them in include/game/. If a prototype there
conflicts with what you need, leave that header out and declare locally.

Matched sources of neighbours are in src/ (grep them for struct layouts, globals,
prototypes and idioms of the same subsystem — very useful). symbols/symbol_addrs.txt has names.
docs/NOTES.md has findings from earlier sessions (sessions 30, 36, 37, 38 are the most useful).

## Workflow
1. Pick work by value: docs/FAMILIES.md (`python3 tools/families.py`, unmatched functions that look alike;
   match the smallest member, template the rest), docs/SIMILAR.md (look-alikes of matched code), then
   close Ghidra drafts. Look at 6-10 functions at once.
2. Run `python3 tools/pipeline/asmfacts.py --check drafts.json NAMES` (or plain asmfacts.py NAME) before
   writing, and trust its signature and argument warnings. Write clean C, one batch file per round, fix the
   misses with variants (tools/pipeline/variants.py first), move on after 2-3 fix rounds. Breadth wins.
3. Stop rule: when the only differences left are s-register numbers (sN vs sM, same instructions and
   order), log it after that round and move on. These rarely resolve by hand; plain-C ones can go to the
   permuter.
4. Keep a short log: matched names, and near misses with their diff count (good permuter jobs).

## Patterns that matter with this compiler
- Many game functions only match as C++ (CPP): try both C and CPP when a C version is close.
- Result variable vs early returns changes code layout: `int r = 0; ... r = 1; return r;` often gives the
  duplicated `jr ra` epilogues; early `return` gives shared ones. Try both.
- Store/argument order and which s-register gets which value follow source order of statements and
  declarations: reorder statements/declarations when only registers differ.
- `ori rX, $zero, 0` vs `move rX, $zero` for an argument: the ori form often comes from passing a local
  variable (`int z = 0; f(..., z, ...)`) instead of a literal; `or rX,$zero,$zero` is a null pointer.
- A value kept in a stack slot across a call (sw x, N(sp) with no reason) means a local whose address is
  taken or a small struct/holder object (`struct H { T *p; int v; H(...) }` in C++).
- Struct copies: an 8-byte-per-iteration lw/lw/sw/sw loop is a struct assignment of an int-aligned struct.
- Jump tables: dump them with `grep -A40 "dlabel jtbl_XXXXXXXX" asm/data/*.s` and write a switch; case
  bodies are laid out in source order, so order the cases like the jump targets.
- `bgtzl/bltz/b` chains on one value are a switch on small values (case 0 / case 1 ...).
- `div; mfhi; slt zero<rem; mflo; addu` is `v / n + (v % n > 0)`.
- rand-based: `(rand() * 0x343FD + 0x269EC3) >> 16 & 0x7FFF` (often cast to unsigned short before %).
- Virtual calls are rare; vptr of Task-derived objects is at +0x44. `if (f & 1) Mem_Free(o)` ends a
  deleting destructor.
- Battle_UnitAt(b->units, i) keeps `addiu base, 0xF4` (decayed array) — use it for units[].
- Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F) with `int z = 0;` as a local.
- An unreachable `b .; nop` after a function comes from a zero test repeated directly inside the same test, where
  the inner one has an `else` (or a second `return`) that can never run: SNC drops the dead arm and leaves an empty
  loop at the end of the function. A virtual `delete p` inside `if (p)` does it, and so does an inline accessor:
  `inline E *Data(S *s) { if (s->data) return s->data; return 0; }` used as `if (s->data) { delete[] Data(s); ... }`
  (CharaAnimPaks_Release, BattleUnit_Dtor). A repeated `if (u->f14 < 2)` works too (BattleUnit_PlayActionVoice). Other code between the two
  tests, or `? :` instead of if/else, did not give the tail in small tests.
- %lo folded into a load (lw x, %lo(sym)(reg)) vs separate addiu depends on how the global is accessed
  (array index vs pointer); try both.

- Float comparisons must keep their exact form: `!(x <= 360.0f)` and `x > 360.0f` differ for NaN, so the
  compiler emits different branches. Write the test the way the asm branches.
- Clearing a struct in C++ with a value-initialised temporary (`*e = Slot();`) gives the compiler's exact
  copy loop; useful in CPP functions.
- A function's own name and a `func_XXXXXXXX` alias for the same address can both appear (a destructor called
  directly and passed as a pointer to `__vec_delete`); save.py keeps the alias in that case.
- Most quick wins are "glue" code: asset load/release chains (Layout_Release, TexBank_Free, Pak_Request with a
  sprintf'd path). Functions of the same kind look alike: check matched neighbours for a template first.

- Before writing a function from scratch, look it up in docs/SIMILAR.md: if a matched function has the same
  shape, start from its source (tools/fromtemplate.py does the constant/symbol swaps; fix the rest by
  diffing the two functions' asm).

- One shared `return -1`/`return 0` block after a loop (instead of a copy right after an early check) comes
  from wrapping the loop in `if (x) { ... }` rather than `if (!x) return -1;` (func_088FD69C).
- Intrusive-list loops over g_FieldObjLists: `Node *h = HEAD(l); Node *p = h->next; if (p != h) do { ... }
  while (p != HEAD(l));` (the first `next` goes through a head local, the loop condition re-reads the head).
- Stack-slot spills around calls with no s-register come from small holder objects
  (`template<class T> struct R { T *p; R(T *q) : p(q) {} };`, see func_08910808).
- A float struct copied with `lwc1; mfc1; sw` is a plain struct assignment (`o->pos = *v`).
- `slti t, v, 0; bnez t` in place of `bltz v` comes from a clamp template whose bounds are `const T &`
  (`template<class T> static inline void Clamp(T &v, const T &lo, const T &hi)`, func_0891052C).
- Two `ori` on one load of a flags word (`ori a3, a3, 0x1; ori a3, a3, 0x10`) are two bitfield stores
  (`D.b0 = 1; D.b4 = 1;`); `|= 1; |= 0x10` folds to one `ori 0x11` (func_08956374, near miss).
- The same field stored twice in a row (`sw a0, 0x70(s0)` twice) survives when the second name is a
  member of a nested struct in a union with the field (`union { int f70; struct { int id; } k; }`,
  `o->k.id = -1; o->f70 = -1;`, func_088E104C). Two plain members of the union get merged.
- Several loops in one function that each get their own s-registers in the target (counter in s1 in one
  loop, s2 in the next) want a separate loop variable per loop (`int i, k, m;`), not one reused `i`
  (func_088D6278, func_088D6908; one shared `i` gave the right code with permuted s-registers).
- Operand order of a commutative add can follow the variables' names: func_088E1538 wanted
  `addu v0, s4, v0` (sum first) and matched only with two named locals whose names sort in that
  order (`len = sum; ptr = base + off; return len + ptr;`; `size`/`data` gave the swapped order, as
  did every unnamed form). Found by the permuter (`new_var`/`new_var2`); try renaming before reworking.
  Confirmed on func_088EE8A8 (`add.s f22, f20, f22` wanted the step first: `da`/`theta` match, `step`/`a`
  do not): the operand whose variable name sorts first comes first.
- Very large functions: SNC stops inlining past a per-function budget (inline helpers and copy constructors
  then become real calls); use statement macros and explicit field copies there. Saved registers are
  handed out by priority (uses, weighted by loops): an extra or missing use of a long-lived value (e.g. a
  reload through a union alias) can shift its register for the whole function (ScriptOp_Chara).
  `inline __attribute__((always_inline))` (`FORCE_INLINE` in game/force_inline.h) ignores the budget, and the code stays
  the same as when written in place. That is how `ScriptOp_Chara` was split into helpers. Locals that share a stack slot
  have to stay in the caller and go in as `int *&` (vectors as `Vec3WA &`: the temporaries of nested inlines come last on the stack); a helper returning `bool` for "wait" changes the code.
- A 0/1 result masked with `andi 0xFF` before an int store is an explicit cast: `r = (unsigned char)(x == 0);`.
  For an `||` test that branches and masks on each path, assign first and cast after:
  `r = 0; if (a == 0 || a == 1) r = 1; r = (unsigned char)r;` (ScriptOp_Pad; `bool`, inline bool methods and
  `unsigned char` locals all drop the mask).
- Script ops (ScriptOp_*): each case reads its operands with `Script_Arg(s, s->pc[n])` (the compiler hoists
  the shared `s->pc[1]` load into the jump-table dispatch), advances with `s->pc += n;` and the function
  ends `return s->pc;`; stores that may alias force the reload the original has. Row tables at
  `s->ctx->rows` (rows of 480 bytes) are indexed as real arrays (`rows[i].c[j].f`), not byte
  offsets. Two stores of one value whose address chains are both computed before either store are a chained
  assignment `x.b = x.a = v;` (ScriptOp_RenderPos). Values read from the bytecode after a name string are floats
  in place (`((float *)p)[3]`), not ints converted (ScriptOp_Model).
- A constant passed to an `unsigned char` (or any) parameter as `ori rX, zero, 0` instead of `move rX, zero`
  came through a variable: `unsigned char q = 0; f(.., q, ..)` (ScriptOp_Sound); a literal gives `move`.
- Operand pointers loaded before the `s->pc` store (`lw a0, 0(sp)` above `sw v0, 8(s0)`) mean the values
  were copied to int locals first: `s->pc = Script_ReadOpOperands2(..); x = *a; y = *b; f(x, y);`.
- `e = g->arr; e += i; e->f` keeps the array base add (`addiu +4; addu; lw 0x20`), `&g->arr[i]` and
  `g->arr[i].f` fold the offsets into one.
- Script ops where `pc` (s1) is both the hoisted `s->pc` and a reloaded value after a call
  (`if (..) { call; } s->pc = s->pc + 1;`) have no function-wide `int *pc = s->pc;`: read `s->pc` in each
  case and assign the local only where the original does (ScriptOp_Control).
- `cond ? 1 : 0` stored to two fields with a merged second store and `move rX, zero` (not `ori`) on the
  false side is `s->res2 = (cond) ? (s->res = 1) : (s->res = 0);` (ScriptOp_Save, ScriptOp_Motion); with
  values `s->res2 = b ? (s->res = w1) : (s->res = w2);`. Assigning a local in each branch gives `ori 0`.
- `base + off` with the offset loaded before the base (and before other row loads): read the offset into a
  local first (`int off = s->pc[2]; r->f = s->base + off;`).
- Text_Parse takes 11 arguments (three on the stack); Ghidra drops arguments of short helpers often:
  check `a0..a3/t0..t3` set before each jal.
- Function-wide `int x, y;` whose address is taken in one case (`MessageSpeed_GetRates(&x, &y)`) live on the
  stack, and every case that assigns them stores through sp (ScriptOp_Motion).
- Two branch stores to the same field that the target keeps separate (store in the jump's delay slot, then
  the other branch stores again) are not merged when one branch writes through a different lvalue:
  `if (v) f->f48 |= M; else *(unsigned int *)((char *)f + 0x48) = f->f48 & ~M;` (ScriptOp_Field case 44).
- Argument-register order of short-lived locals follows declaration order: in Field_RequestResidentPak
  `int k; BgField *bg;` (constant first) put k in a0 and bg in a1; the reverse order swaps them.
- A 16-byte aligned copy of a vector at sp+0x10 with an unused 16 bytes below it is a C++ by-value
  parameter passed on by value (`void f(.., V pos) { g(o, pos); }` with the aligned V and its copy
  constructor), not a local copy (func_088DCBA0).

- EDG puts a class's vptr after that class's own data members. For objects with the vptr at +0x44 and more
  fields after it, put the 0x44 bytes and the virtuals in a base class and the extra fields in a derived class
  (StatusMenu_DrawExtraPanel: `o->items[i].Update()` over an array of 0x50-byte objects, vtable +0x10).
- A local struct copied field by field and then partly overwritten (`p = o->sub; p.on = 1;`) is written as
  explicit field copies, not a struct assignment (EquipMenu_Start, Sg_Start).

- Braces matter: `if (c) { return 0; }` and `if (c) return 0;` compile to different block layouts (the braced
  return gets its own block further down). When only branch targets and an epilogue's position differ, try
  the other form (Gallery_GetEntry, func_0891149C).

- `p = Mem_New(n); if (p) Ctor(p);` with the result kept in one temporary across several such allocations is
  C++ `x = new T;` (T with a constructor; define `inline void *operator new(unsigned n) { return Mem_New(n); }`),
  e.g. Battle_Enter. A discarded `new T;` gives the same call without the store.
- Battle_UnitAt in loops: `BattleUnit *u = Battle_UnitAt(b->units, i); if (u) f(u);` calls the inline once;
  `bool has = Battle_UnitAt(...) != 0; if (has) f(Battle_UnitAt(...));` gives the `sltu` form. Check which one
  the asm has (Battle_UpdateResume vs Battle_TickEffects).
- Big switch tables that return constants: a result variable with `break`s (one shared return) matched where
  `return` in every case did not (BattleUnit_PlayStateMotion).

- `p = Alloc(...); x = 0; if (p) { Ctor(p); x = p; } o->f = x;` with a game allocator other than Mem_New (e.g.
  func_088E1A24) is placement new: `inline void *operator new(unsigned, void *p) { return p; }` and
  `x = new (func_088E1A24(400, 1)) T;` (Actor_CreateLookPose). Game constructors written as plain C calls
  (Task_Ctor, the vtable store, Layout_Init, `__vec_new(arr, n, size, ctor)`) match as C.

- A big stack frame that builds a struct, copies it field by field to sp+0 and passes `sp` is a C++ struct
  passed by value: `A a; f(o, a);` with an inline A() constructor (body order = store order). A 16-byte
  vector member copied as x,y,z only (no w, no padding) is a VFPU-style vector with its own copy
  constructor and `__attribute__((aligned(16)))`; its w is copied as an int by the default assignment
  (BattleUnit_PlayHitEffect).
- Wrong Ghidra signatures with floats: SNC passes floats in $f12.. independently of the int registers, so a
  draft like `f(float, float, int o, ...)` can really be `f(O *o, float, float, ...)`; read the a0 use.

- `jal rand` followed by `sw v0, 0(sp)` and later `sw state, 0(sp)` is a small C++ RNG object with its state
  in a stack slot: `struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s *
  0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };` (BattleCmd_PickRandom). C++ `bool` results show as
  `sltu; andi 0xFF` (BattleUnit_CheckCond).

- STL containers: the game uses STLport (ProDG's C++ library). include/game/stl.h has our own minimal
  `List<T>` with the same shapes: `size()` is `distance(begin(), end())` through const iterators (begin/end
  temporaries copied once, the iterator copied into a local, an empty bidirectional_iterator_tag byte at
  sp+N), `erase()` unlinks and frees, `back()` is `*(--end())`. Signs in the asm: `sb zero, N(sp)` plus a
  counting loop of `xor; sltu; andi 0xFF` (BattleUnit_RunPropShowEvents, func_0890F374; about 45 functions use it).

- Close drafts (Ghidra or m2c): fix the draft itself first until it matches (a cast type, a missing call
  argument, a byte offset m2c scaled), then write the clean version in the draft's statement order and with
  its separate counters/temporaries. Rewriting from scratch often drifts far (func_088F0A64: 1 -> 57 -> 0).
- Saved registers follow the order in which locals are first defined. A dead early assignment
  (`gs = 0;` before `t = 0;`, then `gs = &g_GameState;` after the call) gives `gs` the first saved
  register while its address is still computed after the call (ScriptOp_Save case 4).
- A function-scope struct that is stored and then reloaded field by field (only the last store forwarded)
  has its address taken somewhere: an unused `V4 *pt = &t;` at function scope is enough (ScriptOp_Params
  case 24).
- `x = c / n` in one branch and an untouched variable in the other, with a nop in the condition's delay
  slot: write the else as a real assignment of the same constant (`else r3 = 0.0f;` after `r3 = 0.0f`). The
  move is deleted after delay-slot filling and leaves the nop. A bool built from an early-return inline
  helper (`if (tg) return cmp; return true;`) masks only the compare path (ScriptOp_Params cases 27, 34).
- A switch on a small range is compiled as a compare chain: the first case in source order is the
  fall-through and the others are tested in source order (ScriptOp_Proc case 54 needs `case 0:` first).
- When the target keeps the script pc in v0 (the return register) through the whole function, there is
  no `pc` local: write `s->pc += 2; return s->pc;` and end with `s->pc = ...; return s->pc;`
  (ScriptOp_Flow).
- A `default: break;` written as the last label moves the code after the switch to the end of the
  function (the target jumps there from case 0 with `b`); without it SNC places that block right after
  the first empty case (ScriptOp_Flow).
- A local the target places at the end of the frame (after every case-local slot) belongs to an inline
  helper: SNC allocates inlined locals after the caller's (ScriptOp_Effect scale matrix:
  `inline void Scale(Mat *m, const F4 *v) { Mat sm; ... }`).
- A read-modify-write that keeps a redundant `and ~bit` before `or bit` comes from an inline setter with a
  bool argument (`void Set13(bool on) { f90 = (f90 & ~0x2000) | (on << 13); }`); a literal or a bitfield
  folds to the `or` alone (ScriptOp_Effect case 107).
- Zeroed vectors written through a temporary (`P z; z.x = z.y = z.z = 0; C.pos = z;`) give the stack
  stores plus the integer copy with the uninitialised w (ScriptOp_Effect).
- Codex batch (Chara_LoadData and the skill/damage helpers) found: a switch whose case ranges share one
  return (`case 154: case 158 ... case 182: return x;`) closes a 20-instruction gap; an inline do-while
  helper for a channel traversal fixed six register differences; an unsigned counter gives the right
  compare operand order; reading through `unsigned char *` gives `lbu` with the original displacement;
  a local scale (`float k = ...; k * atk`) fixes `mul.s` operand order; a local Rng object restores stack
  offsets; an aligned three-float bound instead of a four-float vector fixes a copy; branch-specific
  vector locals with explicit XYZ copies fix stack layout where a shared inline difference helper did not.

- Codex batch (battle movement, skills, events) found: returning C++ `bool` can drop a saved register;
  a struct passed by value reproduces the caller-side copies; declaring a vector local between two
  others moves the stack offsets of everything after it (locals are laid out in declaration order);
  a byte array address kept in an `unsigned int` local gives the original `addu` operand order;
  reading a byte field through a byte-typed view keeps `lbu` instead of a word load and mask; taking
  an output pointer before initialising another pointer fixes call-argument order; arrays of a
  struct with a constructor need a default constructor.

- Loop store sinking means -O3 (fcm=2). -O2 sets fcm=1, which only moves stores out of loops without
  conditional control flow. If the target loads a struct's fields into saved registers before a loop
  with branches, keeps them there, and stores them back after the loop, that file was built with
  `-O3` (same as -O2 plus fcm=2 and mopt=4; `#pragma control fcm=2` reproduces it for testing).
  ScriptOp_ActorAi only matches this way. In a test, all 2406 matched game functions that could be checked, and the
  other script ops, compile to the same bytes with -O2 and -O3, so -O2 matches do not show that a file was
  built with -O2. It is probably a mix per file: Proc_UpdateInput has such a loop but the target keeps the
  vector in memory, which only -O2 gives. Try `-O3` on every stuck function that has a loop with
  vectors or struct fields: GameCamera_UpdateOnPath went from 83 differences to 0 with it. In bt.py use `//== NAME O3`
  (C++), `O3C` (C) or `O3X` (old dialect).
- SNC allocates stack slots for unused locals. A 16-byte hole in the target frame that nothing touches
  is an unused `P`; a hole in our frame is one of ours that the original did not declare.
- A block's own locals are laid out before those of nested blocks (including a macro's do-while), so
  a temporary that the target places before a local has to be a named variable at the same level.
- `t = u; Len(t)` inside a loop with `t` declared outside it, plus an unused `P *pu = &u;`, gives the
  target's mix: `t.x` stored as an int and reloaded, `u` written as floats and `u.w` reloaded each pass.

- Register allocation can be read from the compiler itself: `python3 tools/pipeline/sncra.py NAME FILE CPP`
  runs the two compiler stages with the code generator's built-in global-allocation trace and prints every
  live range with its priority, whether it crosses a call, its interference count, the source variable or
  expression behind it, and the register it got (or SPILL). Findings so far:
  - The colours the global allocator picks are renumbered afterwards in order of first use, which is why
    saved registers follow definition order. What the allocator really decides is which values share a
    register and which are spilled; compare those, not register names.
  - A spilled variable in our build means its live range lost on priority (uses per block, lower when it
    spans calls) to something else; the trace says to what.
  - `if (x < 1) x = 1; else if (x > 4) x = 4;` builds a merged temporary (".rad") for the result and copies
    it back; adding `else x = x;` makes SNC write x directly in both arms, as the original did in Chara 133.
  - Literal constants used several times become one function-wide invariant value (`OP_ILDLIT`) with its own
    live range and priority; it can take a saved register away from a variable.

- Compiler diagnostics (our own findings, run the stages by hand as `tools/pipeline/sncra.py` does:
  `pspcfe` then `pspcor -O2 -b x.B -d x.D -j x.J -s x.s <trace flags>`):
  | flag | output |
  | --- | --- |
  | `-tt14,0xf7ff` / `-tr14` | global register allocation: live ranges, priorities, colours, spills (bit 0x800 changes the allocation itself; never set it) |
  | `-tt20,0xffffffff` | local register allocation and spill reasons |
  | `-tt19,2048` / `-tt27,2048` | scheduler passes 1 and 2: each ready instruction with its priority |
  | `-tr19` / `-tr27` | dependency graph per block (register, memory and call edges) |
  | `-tt9,0xffffffff` | local optimisation: what was found redundant |
  | `-tt13,0xffffffff` | which values count as global |
  | `-tt25,0xffffffff`, `-tr25` | control-flow graph and block reordering |
  | `-tr<n>` | code after pass n (5 IPA, 7 compress, 8 alias, 9 local opt, 10 optimizer, 13 global detection, 14 GRA, 15 expand, 17 renaming, 18 prep, 20 binding, 21 emit, 25 reorder) |
  The driver's `-Xshow` prints the effective control variables (-O2: alias 3, constp 2, copyp 2, fcm 1,
  flow 1, mopt 3, reg 1, sched 2, sinllev 3, xopt 2, zone 1). There is a third scheduling pass (weights
  1,5) after the two the manual describes. The scheduler breaks priority ties in source order. A static
  non-inline function is not inlined at -O2; only `inline` and in-class definitions are.
  A sweep of the less common control variables (cih, jnm, jnmlev, dejnm, intedge, fltedge, domain, space,
  alnstd, alnref, gprreserve, ...) on ScriptOp_BattleUnit and ScriptOp_ActorAi found nothing better than the defaults.

- Scheduler findings from `-tt19,2048` (pass 1): pass 1 runs in register-pressure mode
  (`zp_pick_reg_min`) and picks the ready instruction with the LOWEST priority; ties go to source order.
  Things that followed from reading it:
  - Pass 2 chains the loads of a block with memory edges, so the load order is pass 1's. A use of a value
    loaded by the previous pick costs +20 (`*a` right after `a` scores 49), so pass 1 never puts a
    dereference straight after its pointer load when another load is ready; no copy or pseudo-op fixes that.
    What does: `s->pc = Script_ReadOpOperands2(...)` with no `p` local and the offset read back as
    `int off = *s->pc;` after `int x = *a;` (ScriptOp_Game case 10: store, `a`, `*a`, `b`, offset, base, `*b`).
    A store forwarded into a reload changes the dependence graph in ways a plain local does not.
  - While a ready load has a consumer in its own block (even a copy into a variable), every other ready
    instruction pays +6 (+3 per further consumer), so the load is issued first. A load whose value is only
    used in later blocks pays nothing and stays in source order. String-skip cases that read `s->pc`
    before a branch and use it after a call: write no `p` local at all and read `s->pc` inside the final
    update, `int n; s->pc = (int *)((char *)s->pc + (((((n = strlen(s->str + K) + 1) + 3) & ~3) / 4) *
    sizeof(int) + W * sizeof(int)));`. SNC then loads `s->pc` once before the branch (no copy, so the
    zero result stores stay first), reloads it after the call and keeps it in s1 across strlen
    (ScriptOp_FieldScene 46 and 91). `(n + 1) + 3` stays two addiu only through the assigned `n`.
  - Only `volatile` makes SNC skip scheduling a block (crit_path_len=9999, pure source order); register,
    address-taken locals, labels, long long, bitfields, arrays and alloca do not.
  - A struct temporary copied to a pointer destination (`P f; f.x = ...; *dst = f;`) loads the uninitialised
    word early unless the temporary's address is taken (`P *pf = &f;`); with it, the load waits behind the
    destination stores as in the original (ScriptOp_ActorAi's FAR fills).
  - A helper that needs its input address computed before its output address writes
    `const P *pv = &v; V3 r; Vfpu_...(&r, pv, ...)`.
  - When the target reloads `s->pc` on both paths around a null check but we reuse the dispatch value
    (`beql` with `addiu a0, a0, k` in the slot), read the call's operands before the check.
  - Byte-offset string skips `(int *)((char *)p + (k * sizeof(int) + sizeof(int)))` keep the add of the
    base last, as in ScriptOp_Effect and Params.
  - A clamp written `MinF(MaxF(v, lo), hi)` with `MaxF { float r = b; if (!(a < b)) r = a; }` and
    `MinF { float r = b; if (a <= b) r = a; }` gives the original's compare-against-variable form.
- Locals are laid out in declaration order walking into nested blocks: a variable the original places
  before an inner block's locals was declared in the enclosing block.
- climb.py's operand swap used to turn `a + b * c` into `b + a * c`; fixed, but climber outputs made
  before 2026-12-20 can contain such changes and should be checked before they are built on.

- The global allocator has two modes, visible in `sncra.py`. With few cross-block values in the whole
  function every priority prints as 0.000 and colours (v0, a0, a1, ...) go out in reverse order of creation.
  With one more value it computes real priorities, colours in ascending order, and splits values shared by
  several cases (`g_Sound`), which renumbers them last. Seen between 9 and 10 live ranges in ScriptOp_Sound:
  giving cases 4 and 26 their own `int *pc` instead of one function-scope variable fixed the registers of
  case 0 without changing any other case. When one case has rotated registers, look for a shared or
  missing local in the *other* cases.
- A constant argument that must be `ori rX, zero, 0` can come through an inline wrapper's `unsigned char`
  parameter (`inline void PlayVoice(..., unsigned char z, ...)` called with 0) without an extra instruction.

- A struct copy whose stack stores should interleave with its destination stores (`swc1 x(sp); sw x(dst);
  swc1 y(sp); ...`) needs a destination pointer that SNC does not think can reach the local vector. How the
  pointer was computed decides that: `int idx = 0; if (vars) idx = *vars; ... units[idx]` makes every copy
  through it conservative (reloads, or all stack stores first), `int idx = s->ctx->vars ? *s->ctx->vars : 0;`
  does not (ScriptOp_BattleUnit cases 0 and 5). To find such a cause quickly, strip the function to the one case
  and vary the prologue.

- When two saved registers are swapped across a whole dispatcher, check which locals are shared between
  cases. A function-scope variable reused by many cases is coloured differently from a fresh local per case,
  and it moves every other value too, while the instructions stay the same. ScriptOp_Event had s1/s2
  reversed in 24 cases; one shared `v`, `id` and `name`, a per-case `a`, and separate `v` in cases 18 and 23
  fixed all of them. Declaration order, dead assignments and dispatch forms had no effect at all.

- EABI passes floats in their own registers, so a prototype's float position cannot be read from the
  registers, but it does change the order of the argument moves. When only `mov.s f12` sits in the wrong
  place before a call, move the float in the prototype (func_08998D3C and func_088F65BC in ScriptOp_ActorAi).
- Clamp with both compares against the same register: `inline float Clamp(const float &v, const float &lo,
  const float &hi) { return v < lo ? lo : (v <= hi ? v : hi); }`.
- SNC canonicalises comparisons by variable name (`c.lt a,b` against `c.le b,a` + inverted branch), so
  renaming a local can break a match. Keep the alphabetical order when renaming (`dist` before `nearest`).
- A spilled value is stored two instructions after its definition, or at the end of the block when fewer
  remain. Two spill stores in the wrong order means one definition has to move; in ScriptOp_ActorAi the address
  comes from a second pointer (`Act *self = pl;`) and `dst = &self->tgt` is set after the loop variable.

- Global allocator priority is (uses + defs) / blocks spanned, weighted by loop depth; live ranges are
  coloured in priority order. Function-wide constants (`OP_ILDLIT`, e.g. the literal 1) get live-range
  pieces of their own and compete with variables: in Chara case 133 a hoisted 1 (2/7 = 0.286) beats
  `aw` (6/23 = 0.261) for the last free register, so `aw` is spilled where the original keeps it.

- A literal used in several places becomes one hoisted function-wide constant that can take a saved
  register from a variable (Chara case 133, found by Codex). Comparing through locals avoids it:
  `int second = 1; int current = slot; ... else if (current == second)`; the generated compare is still
  `ori a0, zero, 1; bne`, but the constant is no longer hoisted ahead of the loop.

- From finishing ScriptOp_Chara:
  - A global read that the target places in a branch delay slot, ahead of an if/else, may be read
    separately inside both branches in the source (`func(g_Save.f8)` in each arm); SNC merges and hoists it.
  - In `x & m` SNC orders the operands by kind: a constant (even a hoisted one in a saved register) goes
    second, a variable first. Write the literal (`& ~3`) when the target has the mask second.
  - Loads from one struct and address computations (`&g_Save.fCC4`) follow source order when priorities
    tie; if the base pointer must die in a temporary, put the address computations before the last load.
  - A batch of permutations through the parallel runner (claude-wip/prun.py, exact count mode) finds these
    in a minute; Codex plus the runner finished a 6002-instruction function from 98%.
- (ScriptOp_FieldObj) Working case by case beats scoring a whole script op: clean each case by hand, count
  register-aware differences for that case only, then combine the exact ones.
- `addiu s2, sp, N` computed early and later `move t0, s2` means the address went through a pointer local
  (`P *ps = &sc;`); where that line stands among the other statements decides the instruction's place, even
  when the target only shows the `addiu` a few slots earlier than the other arguments.
- `delete obj;` through a variable gives `addiu a0, vtable, 8; lh; lw 4(a0)`; hand-written vtable calls fold the 8.
- `if (f->flags & 4) f->flags &= ~4; ... f->flags |= 8;` on the field itself schedules differently from a
  `flags` local, although both end with the value in a register.
- `beql a0, zero` with the value also stored (`o = *a; if (o) o->x = *b;`) comes from a local; `if (*a) (*a)->x`
  reloads differently.
- In a compare-chain switch, writing two cases with the same first load separately puts the rest of the
  dispatch after the first body; merging them (`case 0: case 1:` plus an `if`) puts it before.

- From the parallel run below 0x088C0000 (about 140 functions):
  - Prototypes: a `bool` parameter (Sound_PlaySeIndex, Layout_PlayMotion) keeps the literal 1 from being
    shared or hoisted and fixes the argument order. A callee declared `int` instead of `void` also changes
    argument scheduling.
  - Compare the meaning with the asm before permuting. SaveMenu_UpdateMain was two differences away because the
    draft made a call in every branch and the target makes it in one; no search finds that.
  - Operands of commutative operations and compares can depend on variable names. When only a `mul.s`, `add.s`
    or `c.lt` operand order differs, rename the locals.
  - Constants: `int none = -1;`, `int zero = 0;` or `int one = 1;` as a local passes the constant through a
    register or keeps it inside one switch case. A literal in every compare is hoisted instead.
  - An unused `V *pt = &t;` right after a stack struct or vector keeps it in memory: fields are reloaded, and
    the uninitialised w is not hoisted out of a loop.
  - Vector class behind many actor and battle functions: `struct aligned(16) V { float x, y, z; int w; V() {}
    V(const V &o) : x(o.x), y(o.y), z(o.z) {} };` with the default `operator=`, and operators written as
    `V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o;`. `a += b` needs its own `V n; V *p = &n;`.
  - Struct copies: a memberwise copy constructor gives per-field `lw/sw` and `lbu/sb`; a plain assignment
    copies words. `*(T0 *)&r = tbl[i]` through another type makes the fields reload afterwards.
  - Null-checked list access: `a = list.At(i); use(a->x);` through one shared local gives `b; a0 = 0` with a
    single load. `At(i)->x` duplicates the load in both arms.
  - Long chains returning constants: `r = K;` in an if / else-if chain with one `return r;` at the end.
  - Flag tests: read the row through a second small inline after Flag_Split (`Get(&u->fl[n], q, r)`), and write
    count loops as an inline member (`Any(k)` as `Cnt(k) > 0`).
  - Clamp: `inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }`.
  - Stack layout: outer-block locals get their slots first, inner `{ }` blocks after them, inlined locals last.
    An unused struct local reserves its slot.
  - Function-scope `int i` or `Actor *a` shared by some loops and not by others decides the a0-a3 numbering.
  - `int k = p[3]; q = base + k;` puts the offset load first; `(m + 3)[k * 4]` keeps the offset out of the load.
  - Double constants need `extern const double D_xxx`; adjacent float globals need one symbol each to get
    separate `lui`s.
  - A score of one difference with nothing visible is an unresolved jump table, an unnamed runtime function
    (`__subdf3`, `__muldf3`) or one wrong branch target. Check which before working on it.
  - splat splits some functions at jump-table targets, and can also join a real function to an 8-byte
    `b .; nop` before it (func_08877300 and EquipMenu_UpdateMain). A function pointer or jump table in rodata shows
    where the function really starts.
  - A value stored to the stack before a call and reloaded after it, where ours uses a saved register: a small
    holder object does it (BattleHud_UpdateEven): `struct H { S *s; void *l; H(S *a) : s(a), l(a->layout) {} };`,
    then `H saved(s); ... s = saved.s;`. `S *t = s; S **pt = &t;` also keeps `s` in a stack slot.
  - Sources that only match with -O3: a vector's y/z/w in saved float registers across a loop, usually
    `V u; V *pu = &u; SubTo(u, a, b); d = u;` with `d` declared outside the loop.
  - Repeated work on one index with no sharing means each access goes through its own inline helper.
  - A dead first assignment (`int k = 0;`, `Image *im = 0;`) gives a variable an earlier saved register.
  - An unfilled delay slot before a join usually means a statement sits on the wrong side of an if/else.
  - `bool` return types give `ori v0, zero, 1`; `int` reuses a constant that is already in a register.

- From the pass over 0x088C0000 and up (2026-12-22):
  - Look for a matched twin before drafting. func_088DF6C4 (1176 bytes) came from Actor_UpdateGround and func_088F6320
    from func_088F6830, both almost right on the first draft.
  - Embedded lists: inline `Begin()` / `End()` members on the list give `addiu a0, a0, K; lw a1, 4(a0)`; reading
    `o->head.next` directly folds the offset into the load (func_088DF6C4). A separate inline `Head(i)` does the
    same for list arrays (Minimap_Load).
  - Keeping a compare constant out of a saved register: `switch (k) { case 1: ... }` or `const int k`
    (func_088D84B0), or a copy (`int k = kind;`) passed to an inline that holds the switch (func_0894C218).
  - The opposite, a constant in its own saved register: `int ret = 1; int *pr = &ret;` (func_08943198). `int step = 8;`
    used in both a clamp and a loop step also stops the multiply from being strength-reduced (func_088E1C94).
  - A parameter that is spilled at entry and also lives in a saved register was copied to a local and used
    once more later (func_088D84B0).
  - Reusing one local in a later section makes its live range longer. A new variable for the later section
    changes the saved registers of both (func_088C939C).
  - `v = v2; v++;` and `v = v2 + 1;` give `v` different saved registers (func_088F9320).
  - `n * 2 - 2` followed later by `+ 2` folds away in one statement. Split it (`cnt = n * 2 - 2; ... cnt += 2;`)
    to keep both (func_088F9320).
  - Two branches that differ only in an address get merged. Writing the address in two forms (`&pts[i]` and
    `(const P *)((const char *)pts + i * 16)`) keeps them apart (func_088F9320).
  - A call nested in another call's arguments: put its result in a local first (`int d = f(...); Show(a->dmg, d);`)
    when the target sets up the other arguments after it (func_088E0800). A constant set up before an earlier call
    is a local written before that call (func_089644BC).
  - A field read through an inline accessor keeps its load after earlier stores to a stack vector
    (func_0894CE3C). A global's field read directly in each branch, not through a local, moves the load into the
    branch delay slot (func_0895D4AC).
  - `lw s3, 12(s5); lw s3, 32(s3); addu s3, s3, a0` (one register for owner, table and element) means indexing at
    each use (`cells[k].idx[i]`), without an element pointer (func_089644BC, func_08965288).
  - Colours: `r = g << 8 | r; r |= a << 24; r |= b << 16;` keeps the load order that one long `|` loses
    (func_089403B0). A struct returned by value and assigned leaves its temporary at the end of the frame
    (func_088C99B0). Each by-value struct parameter of an inline adds one stack copy, so the number of copies
    tells how many levels there were (func_088CAECC).
  - `switch` with one far-away extra case tests the dense part with signed `slti` bounds and a compare chain
    instead of `sltiu` or a jump table (func_0894BEAC).
  - `p.y += 0.35` reloads the double constant with a new `lui` each time; an `extern double` gets its `%hi`
    hoisted into a saved register (func_08966FC8).
  - `~E() { Dtor(&q); }` has no null check on the member; a member class with its own destructor adds one
    (func_089A5DBC).
  - An inline helper that returns `unsigned char` keeps `andi 0xFF; andi 1` (func_0894C218).
  - `(char *)((unsigned)p + 0xCC000u)` loads the constant again; `p + 0xCC000` shares it with an earlier use
    (func_088EDE24, func_088F9F74).
  - Code after an endless loop with no epilogue is a separate function; split it in symbols/symbol_addrs.txt and
    symbols/modules.tsv, then run tools/split.sh (Game_Main and func_0896C9EC).

### Found while the first half was made readable

- A comparison passed to a `bool` parameter gives `sltu` and `andi 0xFF`. Stored in a `bool` local first, or returned by an inline `bool`
  helper with an early return, it gives no `andi`. An `int` or `unsigned char` passed as `bool` gives `sltu` and `andi`.
- `1` passed as `int` shares one saved register with `return 1` and `== 1`; passed as `bool` it does not. `int playSe = 1; f(playSe);`
  brings the sharing back.
- Braces around a single `return` (`if (x) { return 1; } else { return 0; }`) move the block to the end of the function.
- C code of the form `char zero = 0; ... return 1; return zero;` was an inline `bool` helper with an early return.
- The order of `int` and `float` parameters in a prototype changes the scheduling, though not the registers. If a caller only matches
  with another order, the header is wrong, not the caller.
- Structs with `unsigned char` members that are copied byte by byte have a memberwise copy constructor; a plain copy moves words.
- `*(LayoutColor *)&x` forces x onto the stack; use a real `LayoutColor` local. Temporaries of structs passed by value come after all
  locals in the frame, and the locals of an inlined helper come last.
- `const X &` in an inline helper makes the address of a local a pointer that is kept over a loop.
- A function with an extra first `out` pointer usually returns a struct.
- Virtual calls through a cast to another class compute the address once more than calls on the real type. The vtable pointer sits
  where the first virtual function is declared.
- `*(dir + strlen(dir + 4) - 1)` and `dir[strlen(dir + 4) - 1]` fold the address differently.
- A function that no longer matches after joining its module may only need the other optimisation level for the whole module.
- A block moved into an inline helper keeps the code when its locals are plain values. Vector and color locals move in the frame, so
  drawing code often has to stay in one piece (`tools/split_long.py` tries all blocks).

## Compiler settings (from the ProDG for PSP compiler manual)
- `-O2` is shorthand for a set of per-function control variables: alias=3, callmod=1, constp=2,
  copyp=2, fcm=1, flow=1, inllev=0, mopt=3, reg=1, sched=2, unroll=0, xopt=2, zone=1. `-O3` only
  raises mopt to 4 (strength reduction) and fcm to 2. branchless and ivrep stay 0, so ternaries branch
  and loop counters are not rewritten unless the source does it.
- `#pragma control mopt=2` (or any other variable) on the line before a function changes it for that
  function only. Never commit one, but it is a quick test of what the original might have had: mopt=2
  takes func_089564D0 from 18 to 9 off, because the global's `%hi` is then rebuilt after each call.
- The `register` keyword is ignored. Saved registers come from priority-based colouring, so a value
  used more inside the loop takes the lower s-register; changing how often or where a value is used
  changes the order more than declaration order does.
- The C and C++ front ends lower the same source differently. A table walked as `t[i]` from a base
  loaded before the loop matched only as C++ (func_0895EBD4); the same body as C, or with a pointer
  that is incremented, swaps s1 and s3.
- C-only near misses are worth one C++ try before anything else: func_088FB4EC was an a2/a3 swap as C and
  matched as C++ unchanged. A bool field stored as `sltu x, zero, v` in a delay slot comes from a small
  inline setter taking an int (`void SetVisible(int v) { visible = v; }`), and a flag test inside an
  inline `bool Active() const` turned a beql into the plain beqz (func_0895FA50).
- A loop that skips some entries with `next = it + 1; if (...) { it = next; continue; }` gives the
  shared `move s2, s0` on both paths (func_08960388).

- pspsnc lists its control variables in the binary (the `--help` topics need a help file that is not
  shipped): alias asmsched bindreg branchless callmod cmul constp copyp deadstore divide fcm fltacc fltfold
  flow inllev ivrep join mopt onetrip overalign prefetch ptrvol recursive reg relaxalias restrict retpts
  safeintr sched sinllev unroll xopt zone, among others. `python3 tools/pipeline/ctlsweep.py FILE` compiles
  a near miss with `#pragma control VAR=0..4` for each and reports any value that scores better. On
  FieldScene, Game and Sound no value beat the plain -O2 defaults, so remaining near misses are source
  shape, not settings. Never commit a pragma.

- From the compiler manual (reference only):
  - Aliasing at -O2 is declaration-based, not type-based (`relaxalias=0`, like GCC -fno-strict-aliasing).
    Two fields of the same base pointer, or two distinct named objects, are independent; a store through
    one pointer is assumed to hit a load through any other pointer whatever the types. So a reload that
    stays below a store means the two accesses go through different pointers (or a union member); a load
    hoisted above a store means same base or named object. Casting the pointer type does not help.
  - Evaluation order is only fixed between zones: full expressions, `&&`/`||`/`?:`/`,`, and the point just
    before a call. Inside a zone (and with zone=1 across zones) SNC picks the order, which is why splitting
    an operand read into its own statement (`int x = *a;`) moves loads.
  - mopt=3 moves computations to their earliest compute point (common subexpressions, loop invariants),
    which is what hoists addresses such as `&g_Global` to function entry when several cases use it.
  - Global allocation is priority-based graph colouring; scheduling pass 1 runs after it with register
    pressure in mind, then local allocation, then scheduling pass 2. Interprocedural allocation (callers
    using scratch registers across calls to same-file callees) is not visible in the script ops, so
    compiling one function alone is valid.
  - inllev=0 at -O2: only functions declared inline or defined in a class are inlined.
  - Unsuffixed float constants are double (`singleconst=0`).

## Small functions: search loops and constant addresses
- A search loop whose hit block sits inside the loop as the fall-through (`bne a5, a0, next; jr ra; sw ...`)
  leaves with `break` (or a result variable plus `break` when it returns a field). `return` in the same
  place moves the hit block behind the loop (CharaPack_SetBattleEnemyId, func_088150AC versus CharaPack_HasCharaId).
- The cursor form `Entry *cursor = Table + i; do { entry = cursor; ... ++i; ++cursor; } while (i < N);` gives
  `ori rX, zero, 0; addu rX, base, rX` before the loop.
- `lui rX; addu rX, rX, idx; lw %lo(sym)(rX)` (folded low half) is an access through a constant address
  (`((int *)0x08B28E4C)[i]`); `extern int Table[]` gives `lui; addiu; addu` instead (Flag_Get, Flag_Set).
- Result `move v0, zero` is a literal 0; `ori v0, zero, 0` is a variable that holds 0.
- Values kept on the stack around a call instead of in a saved register (`sw a0, 0(sp); jal; lw a0, 0(sp)`):
  a holder with a constructor, read back into a plain local right after the call
  (`R<T> saved(p); int ok = f(p); p = saved.p; if (ok) g(p);`, func_088B6AA4), or a struct local that also
  holds an aggregate passed by address (Osioki_UpdateMode0). A plain struct of scalars is optimised away.
- Struct locals that start above an untouched part of the frame: another struct declared first and kept by an
  unused pointer (`State unused; State *pu = &unused; State local = *s;`, MasterParam_CalcMaxMp).
- `ori rX, zero, HI; slt rY, rX, v` in a clamp (constant in a register instead of `slti`) is
  `template<class T> T Clamp(const T &v, const T &lo, const T &hi)`; the float form gives `mov.s; mtc1; c.le.s`
  (BattleHud_ClampPos, Gauge_SetRate).
- Random rolls use a small class (`Random() : state(rand()) {}`, `unsigned short Next()`); it explains the
  extra `andi 0xFFFF` and the store of the state to the stack (Blink_ShouldRepeat, Random_Range).
- Unit lookups are `Battle_UnitAt(battle->units, i)` from game/battle.h, called once per use, with the test held
  in an int (`int has = Battle_UnitAt(...) != 0;`).
- A value reloaded after a compare (`lw; blez; lw; addiu -1`) was read through a second type (int and unsigned
  members of a union, BattleUnit_TickStun).
- Operands of commutative operations are ordered by variable name, so renaming a local can break a match.
  Verify again after every rename.
- Objects opened and closed around early returns (the same `jal close; ori a1, zero, 2` before every exit) are
  locals with a destructor: `Dir st; ... return &rows[i];` (CharaAnimPaks_Find). Write the class, not the calls.
- State machines with an extra `slti rX, state, N+1` test have an empty case for the last state
  (`case 4: break;`, MainMenuPacks_UpdateLoad). `bnel v0, zero` to the increment means `if (!ok) reset; else state++;`.
- A base pointer and a field loaded from it sharing one register (`lw s0, 0x18(s0)`) is an inline member
  function called on the pointer (`actor->Index()`, Actor_ResolveTurnAngle).
- `return f(...)` to the function itself becomes a loop. A real recursive `jal` needs an inline wrapper around
  the call (Actor_ResolveTurnAngle).
- `x &= ~a; x &= ~b;` that keeps both stores goes through an inline `Clear(mask)` member (Battle_UpdateExtraAttack).
- A constant 1 that ends up in the wrong saved register can come from an argument: `bool` in the callee's
  prototype keeps the argument apart from the `int` ones (Chara_PickSkillCmd).
- Vector helpers: `addiu a1` before `addiu a0` in the call means the operand's address was taken first
  (`const Vec *p = &a; Vec r; Vfpu_Vec3Scale(&r, p, k);`, Actor_MoveTo).
- Colors read from the layout are a 4-byte class built from an int (`Color(int v)`), and packed by a member that
  ORs one channel per statement (BattleHud_DrawResultRow).
- A struct with a memberwise copy constructor (`T(const T &o) { a = o.a; ... }`) copies field by field, with
  `lbu/sb` for the byte members (Sg_Update).
- Wrapping a field read and the call that uses it in an inline helper stops the read from being shared with
  neighbouring code and forces a reload (BattleUnit_RequestHougu, BattleUnit_IsStateDone).
- `inline int Min3(const int &a, const int &b)` (reference parameters) fixes the saved-register order when a
  parameter is clamped on entry (func_088BB928).
- An unused `int pad[2]; int *w = pad;` at function scope reserves an 8-byte hole at the bottom of the frame
  (Battle_CheckUnitDown).
- `addu rX, index, struct` followed by `lbu N(rX)` for a byte array inside a struct is an inline that offsets the
  whole struct pointer by the index (Battle_ResolveFoeCmd).
- A vector helper that returns the callee's output local by value gives the extra int-wise copy before the
  assignment (`pos = Add(pos, off);`, StatusMenu_Update).
- `ori v0, zero, 0` as the default result of a table lookup is a pointer variable (`const int *r = 0;`) that
  one case assigns (SgEntry_GetLevelFlags).
- List loops that store the iterator to the stack twice use game/stl.h with the iterator declared first and
  assigned afterwards (`iterator it; it = list.begin();`, BattleUnit_Release).
- Array helpers: `addu rX, index, base` (index first) needs the array itself in the expression, so make the
  table a template argument or index the global directly; an `int *table` parameter gives base first
  (Actor_SelectFace).
- Parameters spilled to the stack (`sw a0/a1, N(sp)` after a branch, reloaded after a call, no s-registers): copy the
  parameters to locals before the test, test the local, build a two-field holder and read the values back:
  `int g = flags; Obj *q = self; if (q) { Holder h(q, g); f(h.self); q = h.self; g = h.flags; ... }`
  (func_08915154, NameEntryRes_Dtor). The holder's constructor must assign in its body, not in an initialiser list; the
  order of those assignments is the order of the stores. In a loop, make a new holder in each pass (func_08912FB4).
- The same spill with several values, or with stack slots shared between branches or loops: declare one holder without
  arguments at the top and fill it through a member that returns `*this` (`Holder &Size(int s) { size = s; return
  *this; }`, func_088FDE60). A constructor per branch gives each branch its own slot, and a `void` setter puts the
  values back into saved registers.
- Teardown loops that spill the index and a byte offset (`sw i; sw off` around the call): keep both as variables, set
  `off = 0` inside `if (i < n) { off = 0; do { ... } while (i < n); }` and use a two-field holder (func_0895576C,
  func_089172BC).
- When only a1 and a2 are swapped between two halves of a function, reuse the variable of the first half in the second
  (func_088FDE60 uses one variable for the buffer size and then for the byte offset).
- A counter kept in t0 and moved to v0 only at the end is returned through a one-field struct
  (`Count c; c.v = n; return c.v;`, func_0895AA60).
- `sltu`/`sltiu` results without `andi 0xFF`, with the field loaded again for the second test, come from inline
  accessors that return `int` or `unsigned` instead of `bool` (func_08953B00).
- Counts or pointers read in source order before a constant is set (a load, then `i = 0`, where ours swaps them): mark
  the field `volatile` (func_089078BC, `volatile int partCount`). The undocumented switch `-Xdefvol` treats every
  field that way. With `-O2 -Xsched=1 -Xdefvol -Xalias=0` seven functions from 0x0890776C to 0x089078BC match under one
  set of flags, so it is probably what that source file was built with.
- Only the order of argument registers differs before a call that also takes a float (`addiu a2; move a1; addiu a3`
  where ours sets a3 first): the float is in another place in the parameter list. It always goes in f12, so the
  callee does not show the position; only the scheduling in the caller does. Try each position in the prototype.
- `beql i, first` where ours has `beql first, i`: make one of the two compared variables `unsigned`.
- `if (f(...) == true)` with a hoisted `1` in a saved register means the callee was declared `int`; declare it `bool`.
- Large body followed by a shared `return 0` block: wrap the body in `if (a && b) { ... return 1; } return 0;` instead of
  returning early (seen in the unmatched func_08953610).
- The same sum computed again for each vertex (`add.s` repeated): read the stored field back,
  `vt[1].x = vt[0].x + 32.0f; vt[3].x = vt[2].x + 32.0f;` (func_0893BE80).
- A colour or alpha expression written inside the inner loop is hoisted to the loop's preheader, where the original has
  it. The same expression in a local before the loop lands earlier (func_088FA5F8).
- A state test in a free inline function (`IsDown(Pad *p, int i)`) folds the field offset; the same test as a member
  function makes its own base pointer (Pad_Update).
- `int add = x | y; b |= add;` swaps the operands of the final `or`; `V *out = &r;` before the call sets a0 before a1
  (Pad_Update).
- Constants loaded before a null test (`int layer = 4; int pri = 1; if (o->log)`) are declared before that test, and
  `int state = o->state;` before the next field read keeps the load order (Backlog_Draw).
- A local that has to be computed between a compare and its branch: store the compare in a `bool`, set the local, then
  test the `bool` (func_089A5238). An unused 16-byte hole at the bottom of the frame is an unused local kept by a pointer
  (`u64 pad[2]; u64 *pp = pad;`, or two aligned vectors in Pad_Update).

- A stack struct with an unused holder pointer (`P *pv = &v;`) gets its address materialised at the declaration, which
  moves the stores around it (func_088F2104).
- `mul.s f, K, x` with the constant first is `float r = K; r *= x;`, for example in an inline helper (func_089506D0).
- `((g << 8 | r) | a << 24) | b << 16` in the asm is a colour packed as `((a << 24) | (b << 16)) | ((g << 8) | r)`.
- `lbu; andi 0xFF` before an int to float conversion is a value passed through an inline `float f(unsigned char v)`.
- A struct copied member by member with a trailing `lbu/sb` is a C++ copy constructor that lists every member
  (func_088CFCD4). The loops there index through a base local: `Item *b = l.items; Item *it = &b[i];`.
- Loops with the same body can still differ in `x[n] = v; n++;` against `x[n++] = v;`.
- When only the numbering of s-registers differs, a dead `= 0` on the locals in the order of the target's registers
  usually fixes it (func_0895511C, func_088E4048).
- The C runtime start code reads weak symbols (`extern int x __attribute__((weak)); if (&x)`), built with GCC 3.3.3 `-O3`.
- `move a0, v0` right after an allocation, with a0 tested and v0 stored, is `new T` through an inline `operator new`
  (func_08916CBC). A pointer kept in v0, tested there and moved in the delay slot of the next call, is an `int p` that is
  reused for the result of that call (Dialog_GetError).
- Clamps: `lui 1.0` before the compare means the limits are locals passed by address or reference,
  `lo = 0.0f; hi = 1.0f; m = x; k = Clamp(&m, &lo, &hi);`. In C the locals keep their stack slot after an earlier struct,
  in C++ template references move that struct up by 16 bytes (func_08919BB0, func_088F4668, Sound_PlaySe).
- Text_Draw and Gfx_DrawPoly take their float arguments first; with that prototype the loads and the colour come out in
  the right order (func_0893F510, func_088CBF64).
- Conversions `mtc1; cvt.s.w` before unrelated work are float locals: `float fx = x, fy = y;` (func_088CBF64).
- Pool search functions compute `next = (i + 1) % max` and the element pointer before they store the id through an inline
  setter with a `short` parameter (func_0894D4FC, func_08943750, func_089554A8).
- `and rX, sN, 0xFF` before a byte store is an inline setter with an `unsigned char` parameter; the same setter for floats
  keeps two separate stores instead of one shared store (func_0895F960).
- A second load of a local whose address was passed to a call is a union or a cast on the second read (func_08956770).
- List walks in the `bnel`/`beql` form: `n = &list->head; for (n = n->next; n != &list->head; n = n->next)` with `n = 0`
  and `o = 0` at the top of the function (func_088DC8BC).
- Argument registers that are skipped belong to 64-bit parameters (func_0890B3C0).
- Constants shared between an argument and a return value stay separate when the parameter is `unsigned char`
  (func_088E0E7C). Renaming a local can flip the operand order of a commutative operation (func_088EF0C0).
- Findings of 2026-12-23 (third batch):
  - A dead `T *s = 0;` or `int t = 0;` at function scope moves that variable to an earlier register even when it is
    only assigned inside the loop (Slot_StopById, func_08953C60).
  - STL `reserve` for ints: the tag objects are real locals. Two empty structs plus one struct with a zeroing
    constructor per level give the single `sb zero` at sp+2 and sp+5 (func_089A6670, func_089A616C).
  - A one-argument clamp that ends in `bc1tl end; mov.s f, zero` is a nested ternary
    (`x > 1 ? 1 : x < 0 ? 0 : x`), an if/else chain gives `bc1fl` (func_08945908).
  - Integers clamped twice (`bgtzl; slti; beql; ...; bgtzl`) are `MIN(MAX(x, 0), 255)` macros: the inner maximum is
    evaluated twice (func_08949650).
  - Reading all fields into locals of one block before storing them (`int r = o->r, g = o->g, ...;`) loads
    everything first, float fields included (func_0894A2F8).
  - Constants compared with a `lhu` value are shared with stored constants of the same type; a cast of the compared
    value to unsigned keeps them apart (func_088F0B60).
  - A step constant that stays in a saved register but is added as an immediate is a `short` set from a byte
    variable before the preceding call (func_088E240C).
  - `int none = -1;` used for every store keeps -1 in a saved register (func_08960418). Loading a pointer and its
    type before the null test needs both as locals (func_08908F7C).

- Findings from the 2026-12-23 night batch:
  - A copy of a value right before a switch or a call (`or a0, s0, 0`, `or s3, s1, 0`) comes from an inlined helper that
    takes the value as a parameter: `static inline void Rot(Obj *o, int mode) { switch (mode) ... }` (func_0894A914).
    One helper with the pointers already loaded (`Apply(o, p, o->keys, o->cur->head, i, o->time)`) also fixes the order of
    loads shared by two branches that make the same call (func_088E6984).
  - Repeated blocks that differ in one target address are one helper with a pointer parameter (`float *flip`).
  - A digit pattern `base + n / 10`, `base + n % 10` whose constant is loaded into its own register is a small helper
    `Digit(layout, name, d)` (func_088CAA50).
  - `*(cond ? &a : &b)` keeps both colours on the stack and loads through the address.
  - A colour returned from a call, stored and passed on through one register: `U k; k.u = Get().u; f(k.u);` with a union
    return type.
  - `int *p = &x; *p = 0; Call(id, p);` puts the zero store before the spills that follow it (Atrac_Decode).
  - A `1` stored in several places from one saved register is a local (`on = 1;`) assigned where the target loads it.
  - `B *b = 0;` as the first declaration removes an extra copy of a pointer (func_088FB048). Relocating a pointer table is
    `p = p ? p + (int)&p : 0` with array indexing in the loop.
  - Two STL-like `clear()` calls in a row load both `begin` pointers before clearing (func_08962110).

- **Local names break ties**: when two float operands are otherwise equal, SNC picks the operand order from the
  alphabetical order of the local names. func_08906848 is 2 instructions off with 200 different names and matches
  with any name that sorts after `z` (`zw`, `zero`). If only the order of a commutative operand pair is left,
  rename the local so it sorts before or after the other one.
- **Command buffers and pooled constants**: constants with the same value are pooled per signedness, so the `op`
  field of a render command must be `unsigned` while the other fields stay `int` (func_0890059C).
  `int a = 1; if (x) a = 0;` gives the `bnel` with `ori rX, zero, 0` in the slot.
- **Colours**: pack them with a macro instead of an inline function, and compute float coordinates into locals
  before the call (func_088C3678). In one flat `|` chain the last term is evaluated first, then the first, second
  and third (func_08907024). An extra `case 3: break;` gives the balanced compare tree there.
- **Loops**: dead initialisers in the target's register order before the loop place its short-lived locals
  (func_08964070). An int used directly in a float expression inside the loop (`s * iw`) gives the hoisted
  conversion with the right operand order (func_0894C6D0). One function-scope counter shared by two loops shares
  its spill slot, and `P *pc = &cr;` keeps a temporary in memory (func_088F74D0).
- **`beql` delay slots** are nullified when the branch is not taken: the instruction there belongs to the target
  block, not to the fall-through.

- **Dead initialiser at the declaration** (`Prim *prim = 0;`, `Tween *tw = 0;`) gives the variable an early internal
  number, and its later live range is then coloured last. This fixes a pure rotation of registers that no reshaping of the
  loops touches. The opposite, `f(&a); p = &a;` instead of `p = &a; f(p);`, lowers a pointer's priority.
- **Tell-tale for `-O3`**: fields of a stack struct are kept in registers or spill slots before a loop and written back
  after it (func_08905040, func_088C65FC).
- **Hoisted constants and types**: a constant is only reused across blocks when the types agree. If ours keeps `1` in a
  register and the target loads it again, try `bool` or `unsigned char` for that parameter. `int none = -1;` compared as
  `none != x` gives a hoisted `-1` as the first operand.
- **`a || b` and operand order** follow the alphabetical order of the names as well, not the source order.
- **Shared locals**: loops that reuse one function-scope `int x, y, i;` share spill slots; separate `for (int x ...)`
  declarations give extra slots and a bigger frame.
- **Colour chains**: `(a << 24 | b << 16) | (g << 8 | r)` stops SNC from folding `g | r` into one constant per branch
  while the colour is still hoisted out of a loop.
- **Unexplained copies into argument registers** can mean the callee has one more parameter than its prototype
  (File_Load's callee has three).
- **By-value aligned vectors** with a copy constructor, passed on by value, give the 16-byte copy on the stack
  (func_088DCBA0, func_088DCA94).
- **Fixed address or symbol**: for the save flags and variables a literal base (`((int *)0x08B2924C)[i]`) is not hoisted out
  of a loop, an array symbol is (Text_Parse, Text_Expand).
- **Check jump tables with bt.py**: equal code is not enough, cases that share a body or an empty `case 41: break;` only
  show in the table.

- **Callee prototypes decide more than the ABI**: the position of float parameters changes scheduling and registers (try
  floats first: func_088C1E50, func_088C4248), and an `unsigned` or `bool` parameter decides whether a constant 1 is hoisted.
- **Strength reduction**: `p[i]` with an int and `p + (unsigned)i` through an inline getter stay two separate walkers
  (func_088E5A90). A separate `last--` counter with the source pointer computed before the memcpy does the same
  (func_088F1748).
- **Clamp forms**: `T r = lo; if (r <= v) r = Min(v, hi);` with `v` by value gives `c.le.s; bc1f`, `T r = v; if (hi < r) r = hi;`
  gives `c.lt.s; bc1tl`.
- **Self call at the end**: it becomes a loop unless a statement follows it (func_088FE630 resets its flag there).
- **Sentinel lists**: `B *end = &h->head; B *b = end->prev; while (b != end)` keeps the list head in a register
  (func_0890BFF0). `int neg = x < 0; if (neg)` gives `slti; bnez` instead of `bltz`.
- **Split live ranges**: loading the same pointer field into a new local inside each switch case, or a block-scoped local per
  repeated lookup, fixes the s-register order (func_088E043C, func_08964E6C).
- **Float stores** drop a cached load of a global pointer, int stores do not. An array member of a stack struct is reloaded
  after it is zeroed, a plain int member is forwarded.
- **Two functions under one symbol**: if the last instructions do not belong to the function and a vtable points at them, add
  the symbol and run `tools/split.sh` (func_088C3E18 after func_088C3CC8).
- Sprite and fan drawers (func_0894E7FC, func_0894F140, func_0894F74C): build the matrices in the function body,
  not in an inline helper, so they sit at sp+0 with the other struct locals after them; pack colours as
  `((a) << 24 | b << 16) | (g << 8 | r)`; write a fading alpha as `a + i * step` in the loop, not as a running
  variable; give the first segment count its own variable.
- When one `mul.s`/`div.s` in a run of setup lines is a slot or two off, move the plain field loads
  (`a = s->a;`) between the float statements too. In func_0894F74C no order of the five float lines matched
  on its own; the match needed one load placed between them.
- When only s-register numbers differ, run `tools/pipeline/sncra.py`: values with the same priority get s0, s1, s2...
  in descending TN order, so the value created last gets s0. A constant kept in one variable is numbered at its
  first line. To load it early but number it late, copy it: `limit = 0x80000;` at the top, `size = limit;` after
  the other locals, then use both (func_08956374). `char *end = p;` after `used = p - base;` does the same for a pointer.
- One load a slot or two off near a pointer that is used many times: give the pointer a second name just before
  the loads (`Param *q = p;`) and use that from there on (func_08914F5C).
- CSE-hoisted expression vs an explicit early local: when an expression used in several later blocks (`(color >> 24) & 0xFF`)
  is written inline at each use site instead of stored in a local early in the dominating block, SNC hoists it to the end of
  that block next to branch constants (`-1`), changing both scheduling and LRA register selection (Text_DrawFormatted).
- Trivially colorable locals in the same block get `$a0`, `$a1`, ... in `TN` creation order regardless of priority (`sncra.py`
  LR order). In Movie_ConvertFrame, moving `(int)v` inside a `ClampFloatToInt(const float &v, const int &lo, const int &hi)`
  helper after `int h = hi;` creates `h` before `x`, flipping `$a0`/`$a1` while keeping the `const &` stack temporary.
- Float register ties and post-call copy propagation (`func_0890AE6C`): declaring `float z = 0.0f;` before `float step = tr->step;`
  and `float rot = z;` creates `TN(0.0f)` before `TN(step)` (they tie at `pr=1.000`), fixing `$f22`/`$f24`. Storing a call result
  into a fresh local (`float u = f(...); if (u != 0.0f) u /= step;`) instead of reusing a parameter stops `<cgr>` copy propagation
  from folding `$f0` into `c.eq.s`.
- File-static global pointer hoisting (`func_089116C8`): declaring a TU-private global pointer as `static SndSys *D_08A29A98;`
  lets SNC prove pointer stores cannot alias it, hoisting its load out of a loop while still reloading it after calls.
- Repeated guard conditions in `if / else if` chains (`func_08968A94`): writing `if (!(flags & 2) && A()) ... else if (!(flags & 2) && B()) ... else if (!(flags & 2) && C()) ...`
  lets jump threading fold the redundant `flags & 2` checks while keeping `&g_Pad` shared only across `A()`/`B()` and reloaded at `C()`.
- Shared-pointer web splitting across two loops (`func_0895BB84`, `Field_LoadLevelData`): declaring one pointer variable (`Node *it;` or `Entry *e;`)
  and reusing it across two consecutive loops causes SNC's web splitter to give the first loop's web a high LR number (after the second loop's
  globals), moving it to the end of the Briggs simplify/color order (`$s5` in `func_0895BB84`, `$t2` in `Field_LoadLevelData`). Resetting `e = entries;`
  before intermediate calls (`Field_LoadLevelData`) keeps `entries` call-free (`#avail=26`) so it coalesces with `$s2` and shifts the remaining loop temps.

- Two names for one pointer parameter, split by position (func_0893FFE8): read the fields through the parameter itself
  (`pos.x = m[12]; pos.y = m[13]; pos.z = m[14];`) and declare the copy after them (`float *mat = m;`, used by the later call).
  With the copy declared first, one load and store of the vector swap places; with no copy at all, the order is right but the
  pointer takes the s-register of the next local. One `int i` shared by all loops of the function fixed its other registers.

- Loads shared by two switch cases and hoisted above the branch (func_088F1120): their order follows the variables, not the
  statements. Function-level `int k = 0; short *c = 0; int e = 0;` in front of the switch, with one case looping on `e`
  (`e = b->n` before and in the increment) and the other on `b->n` directly, gave `lw data; blez; lhu n` where any two
  equal cases gave `lhu; blez; lw`. When two look-alike loops resist, try writing them differently from each other.
- `slt` in front of a loop that reads the source of a copy instead of the copy (`slt v1,a2,t2` before `move v0,a2`) is the
  scheduler moving the compare over the copy, not copy propagation: change the order or priority of the copies.
- Memory that is reloaded after every store but whose first element is kept apart from other pointers comes from a struct
  with an inline `float &operator[](int i) { return (&x)[i]; }` (func_08945E10). Reading the other object through a cast of
  the whole object (`((float *)m)[4 + i]`) keeps its loads behind those stores, while a named field lets SNC hoist them.
- A clamp whose low case sits after the high case (`bc1t` to a block with `mov.s f13,zero`) is
  `v >= lo ? (v <= hi ? v : hi) : lo`; with `v < lo` first the branch is `bc1f`.
- **Prototypes that return a value change the scheduling even when the result is ignored.** Each call to a non-void
  function adds an unused result to the register pressure of its block, and after about eleven such calls in one block
  SNC stops reordering before register allocation: the rest of the block keeps source order. Code that looks like
  `-O2` at the start of a long call sequence and like `-O1` later means the callees return something (the matrix and
  vector helpers return their destination pointer: func_08950F28, func_08952624).
- An early `break` inside a switch case (`if (x) { p += 5; draw = 0; break; }`) makes the compiler add an
  extra block for the default entry of the jump table; spill stores for that path then sit in the block
  instead of before the `jr`. When the target has the stores before the `jr` and the table default points
  straight at the code after the switch, write the case as one if/else chain with a single `break` at the
  end (Text_DrawGlyphs).
- A value computed in both branches of an `if`, stored to two stack slots at different places later, is
  three variables: the computed base (`bw`), the working copy made right after the branches (`cw = bw`)
  and the saved copy made before the loop (`w = cw`). Which of them the loop reads decides whether it is
  taken from the register or reloaded (Text_DrawGlyphs).
- The position of float parameters in a prototype changes the order of argument setup: `(..., int n, float
  x, float y, int a, int b)` and `(..., int n, int a, int b, float x, float y)` use the same registers
  but are scheduled differently at the call (Text_DrawGlyphs).
- Loops over two arrays: `s[i]` / `d[i]` with `for (int i = 0; ...)` declared in the loop give `i` the first
  free register and copy the array pointers in front of the loop (`move t1,a2`); `s++; d++` with one
  shared `i` does not. A switch with several such loops is best scored loop by loop, since each loop is
  allocated on its own (func_088E8C98).
- `((int *)d)[i] = 0` shares the pointer of `d[i].r`, `*(int *)&d[i] = 0` makes a second one.
- Reading bitfields inline in every expression (`(s[i] >> 5 & 0x1F) * 0.587f`, again in the next formula)
  instead of through `float g = ...` locals interleaves the conversions with the first products; the
  order in which integer locals are declared (r, b, g) picks their registers (func_088E8C98).
- `move s6,a1 / lw a1,0(a1) / addiu s6,s6,4` (pointer copied, count read, copy advanced) in front of a loop
  over a counted table is `Rec *v = tab->v;` indexed as `v[i]` everywhere, including inside inline helpers
  that take `(Rec *v, int i, ...)`. A helper that takes `&v[i]` or a pointer that is advanced with `r++`
  folds the copy into `addiu s6,a1,4` (func_0895D8AC).
- When the loop guard reads the copy (`move v0,a2 / slt v1,v0,t2`) and an inlined search helper always
  reads the original (`slt v1,a2,t2`), write the loop directly in the function: parameters and locals of
  an inlined helper are copy-propagated into the guard, plain locals set by `lo = -r;` and then `i = -r`
  are not (func_0891919C).

- When the target jumps over a shared `return r` block to reach the body (`beql a1, 1, body` with the return block
  as the fall-through, also reached from the end of a loop), an empty branch is not enough: SNC inverts the test and
  puts the body first. A dead assignment in that branch (`if (o->flag != 1) { idx = 0; } else { ... }`) is removed
  only after the block layout and keeps the original order (`func_088FEC28`).
- `lwc1` x, y, z into three registers followed by the three `swc1` is a constructor or setter taking three floats
  (`Vec4 p(e->pos.x, e->pos.y, e->pos.z)`); member-by-member copies interleave the loads and stores.

- A second assignment to a local that is otherwise assigned once changes the first scheduling pass even in blocks
  that never touch it, and can emit no code of its own. `func_08901A4C` was two instructions off in an unrelated
  block until `model = o->model;` was repeated before its next use (a dead `model = 0;` has the same effect). Try it
  for every local when only instruction order differs.

- `func_088EF394`: local names decide the operand order of commutative float adds and multiplies (the alphabetically
  first name goes first), so rename locals when only `add.s`/`mul.s` operands are swapped. A `0.0f` initialiser placed
  before the last use of another float makes the two overlap and shifts the FP registers of everything after it; it can
  also turn one spill per branch into a single spill. The first scheduling pass also looks at the source position, so an
  unrelated `int last = -1;` at the start of a block can swap two loads.

- When loop-end increments and saved registers cannot both be matched with `a[i]`, the loop used explicit pointers:
  `i = 0; if (i < n) { d = ...; c = ...; do { ...; c++; w++; i++; } while (i < n); }`. The order of the pointer
  initialisations decides the registers and the order of the `++` statements the increments, with `i++` last
  (`func_0894EF4C`).
- `ori a0, zero, 0` for an argument of a call whose result is stored can be the result variable itself:
  `obj = 0; obj = f(obj, ...);`. It shifts the instruction numbers and with them the scheduling ties around the call
  (`func_08953610`).

- When stack loads will not move above stores through a pointer, SNC assumes the two overlap (edges ending in `g` on
  the stack loads in the `-tr19` trace). Use a union instead of `*(int *)&c = ...`, and assign both the base pointer
  and the pointer derived from it twice (`Sub *s = 0; s = f();`). Then a load written after the stores can still be
  scheduled before them (`func_08949918`).

- Naming a hoisted constant (`scaleU = 1.0f / 480.0f;`) gives it the instruction number of that assignment, usually
  without changing the code. The first scheduling pass adds about 2 points per instruction number, so two such
  constants placed between two statements delay the second one. In `func_08951758` that let the hoisted `-spd` be
  scheduled first and take `f12`, which put `-8.0f` in `f13` as in the target. `-tt19,2048` traces the scores.

- From finishing BattleHud_DrawCmdPanel (`-O3 CPP`, 1558 instructions):
  - At -O3 a direct field read through a pointer variable (`unit->f158`, `*p` on a local pointer) can switch
    loop promotion off for the whole function; the same read through an inline accessor does not. If the
    target loads struct locals before a loop and stores them after it, but our build does not, look for one.
  - An array at a non-zero offset of a struct, read at index 0 (`struct { int a[3]; int v[2]; }`, `t.v[0]`),
    computes the element address first (`addiu a1, a0, 12; lw a1, 0(a1)`).
  - `const int` locals with a literal value leave no instruction, but where they are declared (here the top
    of the inner loop) shifts the spill stores in front of the loop.
  - A pointer set inside a loop and copied to a local after it (`const Act *last = q;`) keeps its own copy.
    The loop pointer then has one use less, which lowers its priority and can swap two saved registers.
  - A struct copy next to a scalar read of the same field gives one shared load when the scalar is read
    through the source pointer; reading it from the copied struct gives a store and a reload.

## Near misses
To share one or work on it in a browser: `python3 tools/decompme.py FUNC best_source.c` and paste the two
files into a new decomp.me scratch (PlayStation Portable, SN Systems SNC). A match found there still goes
through tools/bt.py or tools/collect.py before it counts.
Functions that are a few instructions off are good jobs for the permuter: see tools/permuter/linux/README.md.
- **The name of a called function changes the code.** SNC treats a call as a rarely used path when the callee's name contains
  `stop`, `exit`, `abort`, `error`, `fatal`, `fail` or the word banned in game names (any case, anywhere in the name). In the
  block with that call it avoids s-registers, builds constants and `%hi` again after the call, and keeps live values on the
  stack (`sw` before, `lw` after). A placeholder name such as `func_08912B70` hides this, and holder objects only imitate it.
  - Test: rename one callee at a time in the draft (`Name_Stop`, with the address known to the matcher) and write the function
    plainly. Several callees in the same block can give the same result, so check what the function does and recompile its other
    matched callers before renaming the symbol (`tools/rename.py`, then `tools/split.sh`, `tools/build.py` and
    `tools/verify_changed.py`).
  - The other way round: do not give a function a name with one of these words unless the code of its callers shows it.
  - Named this way: Sound_StopStream, Sound_StopVoice, Sound_StopVoiceById, Script_StopSub, Layout_IsMotionStop,
    Layout_IsMotionStopAt, InfoMatrixEx_IsMotionStop, Dialog_GetError, Heap_NewOrFail, PtrList_NewOrFail, Table_NewRowOrFail.
    The words are certain, the rest of each name is descriptive; Dialog_GetError is a guess.
  - Above 0x088C0000: Heap_FreeOrFail, Heap_NewTaggedOrFail, Sound_StopNote, Sound_StopBank, Sound_StopAt3, Slot_StopById,
    Size_Align16OrFail, Sound_GetStopTimeAt3, ScreenFx_Stop, Mob_CreateOrFail, Model_NewMemoryOrFail,
    Model_NewTaggedMemoryOrFail, List_ClearNoFail_089A51C0, Elem_NewOrFail, Elem_ClearNoFail, Slot_ClearNoFail_08955060, Slot_ClearNoFail_089498A8. Signs in the target: values go to
    `sp` before a call and are read back after it, `lui` of the same global is repeated after the call, no s-registers in a
    function that keeps values over a call. All matched callers of each were compiled again before the rename.
  - The 32 identical list clears from 0x0899EFF8 to 0x0899FEF8 are List_ClearNoFail_<address>. Their real names are probably
    those of STL list members, which carry the banned word in a template argument. They are what Battle_UpdateHits and
    BattleUnit_Load needed.
- Colour blends with an odd conversion order (Actor_ApplyOverlay, Actor_UpdateLightTint): the `cvt.s.w` of the unsigned channel comes before
  that of a difference whose `mtc1` is earlier, and the other channels' `subu/mtc1/cvt` sit before the first `bgez`. SNC hoists an
  expression out of a later block only when the same expression with the same variables occurs elsewhere in the function. Write
  the whole blend inline, with identical text in every block or case, and assign the shared variable again (`from = ...;`, `to = aw;`)
  instead of adding a second one. A block whose target code is not hoisted needs its own variable. Locals for the channel or the
  difference, and blend helpers, all give another order.
- `far = near + 255.0f; from = c ? -1 : 0xFFFFFF;` and the same two statements the other way round differ in registers
  (Actor_ApplyOverlay); in a branch that sets a factor and a colour, the factor comes first (Actor_UpdateLightTint).
- A struct that is copied and then tested: a member-wise constructor or copy constructor lets SNC reuse the loaded first word
  (EquipMenu_Draw, func_088D1330), while a plain struct copy reloads it from the stack. A plain copy of four words uses only three
  temporaries and the fourth word overwrites the first, which is why only the first field is reloaded. Loads are merged only
  when they go through the same pointer, and every struct copy makes its own.
- Allocator priority of a pointer inside a loop counts its uses after copy propagation: reading a field through a pointer and
  copying the struct through the same pointer are two uses, four field reads through one reference are one.
- Library near misses: `_pure_error_` needs `-g` (SNC keeps the unreachable epilogue after an endless loop only with debug info).
  In GCC code a `long long` return tested against 0 gives `or v0, v0, v1`; reading two fields into locals before a compound condition
  changes the load order (func_0899E7B0); reusing one variable for every step changes the saved registers (func_08974D40).
  func_08984B14 only matches with `-fforce-addr`. func_0897C868 is still open: with `-O2 -mtune=r4000` and a likely call branch only the
  order of `li`/`sb` and the stack saves differs (3 instructions).
