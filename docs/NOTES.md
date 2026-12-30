# Fate/Extra CCC (NPJH50505) — RE notes

## Binaries (bin/, never commit)
- jp_dump.bin  — PPSSPP-decrypted JP EBOOT, sha1 ea74f1ccea0b42c416930a92781ad42ae6603a99
- en_eboot.bin — English v1.0 EBOOT (plain ELF), sha1 64773d23a233cc7c86a222714b8516be91f5871a
- en_boot.bin  — BOOT.BIN from EN ISO (zero-filled dummy)

## Layout
- PRX (type 0xFFA0), module name FATE_MAIN, load base in PPSSPP 0x08804000
- .text 0x08804000–0x089A67AC (0x1A27AC bytes), ~6.2k jal targets (+ indirect/virtual)
- 721 VFPU instructions only; section names/symbols stripped
- Engine: Imageepoch "IePSPlib" (C++), CRI middleware (CRI FS 2.56, built "GCC3003 SCE06060010")
- Game compiler: TBD (CRI libs are GCC-based; game code not yet fingerprinted)

## JP vs EN
- Only 231 diff runs / 4751 bytes in loaded segment -> EN = small boot hooks;
  main EN code injected at runtime after PRELOAD.pak (~0x08D5F0F0+, see ccc-tl/translation-tools)

## Known functions (JP addresses, confirmed as jal targets)
- 0x088E7C28 text renderer (GameDrawText)
- 0x088EBBD4 formatted text draw
- 0x088BA4D8 text width measure
- 0x0898CF24 memcpy, 0x0898CE90 memcmp, 0x0898D4A0 strcmp, 0x0898D518 strlen, 0x0898D4D4 strcpy

## 2D library region (ie2d) ~0x088E0000–0x088F3000
- 0x088EDDCC refs ie2d_prim_filter_psp.cpp
- 0x088F19F4 refs ie2d_texbnk_psp.cpp
- 3D: IePSPModel.cpp 0x088FB440, ie3d_shadow.cpp 0x088F9A0C
- main.cpp ref 0x0896C4C4

## Next
- Find libgu (sceGuDrawArray / sceGuScissor) statically linked; trace 2D through-mode draws from ie2d
- Find projection setup (sceGumPerspective-like / proj matrix upload) for 3D aspect
- Compiler fingerprint

## Session 2 (2026-11-25)
- Imports parsed (202 functions, all named via PPSSPP NID table: tools/data/nids.json).
- libgu is statically linked at ~0x08996000; sceGuDrawArray 0x08996ABC, sceGuScissor 0x08997548,
  sceGuSetMatrix 0x08996A90. Only 54 DrawArray call sites; through-mode ones are in ie2d.
- Camera: hfov->vfov uses 480/272 at 0x088F2740; viewport 480x272 stored in camera object.
- EN patch does NOT modify libgu or camera code -> same hook addresses work for JP and EN.
  EN does patch ~31 words in ie2d text drawing (expected).
- Note: PRX relocations use segment-relative values (hi/lo pairs into BSS are relative to 0x229600);
  data addresses need the relocation table to resolve properly (TODO in tools/prx.py).
- Design: docs/4x3-design.md. Symbols: symbols/jp.txt.

## Session 3: frame dump findings (tools/gedump.py)
- Servant select: the moving blue backdrop is 3D (84 perspective draws into the display fb);
  the green menu is a 15x9 grid of 32x32 RAM-texture tiles covering the full screen.
- Narration window: background is a VRAM texture (0x040Exxxx) = copy of the rendered screen,
  drawn in strips; shrinking it misaligned it (the "black bar"). UI is also composed in
  off-screen targets (fb 0xCC000/0xCD000/0xD4000/0xD6000/0xAA000/0x88000).
- Display buffers: VRAM 0x00000 and 0x44000 (512 stride). sceGuDrawBufferList = 0x089968A0 (19 callers).
- Build 4 rules: only touch draws on the display; never shrink VRAM-texture copies; untextured
  full-screen = fade (skip); 3D frames anchor the UI to the bottom unless the previous frame was a
  full-screen 2D menu (>=90% RAM-textured coverage) -> centre.
- Build 5 (user chose "option B"): screens whose 2D layer covers >=80% of a 30x17 grid of
  16px cells (previous frame) are left untouched (menus, narration, load, name entry);
  partial UI over 3D (dialogue) is shrunk towards the bottom. Load screen draws partly bypass
  libgu (direct GE writes), another reason to leave full-screen UI alone.
- ie2d texture tracking (0x088F0EB4) misses some binds: narration strips use VRAM 0x040Exxxx
  but last_tex was stale. Not critical under option B.
- Dumps 6-9: every scene has one colourless s16 sprite (vtype 0x800102, tex 0x040Cxxxx) = copy of
  an off-screen render target over the whole screen; counting it made dialogue scenes look
  "full-screen UI" (Issei unshrunk). Build 6 ignores it. The boot "yellow flash" is drawn with an
  orthographic projection -> ortho matrices are no longer shrunk.
- Build 8: battle HUD was shrunk towards the bottom (top HP bars ended mid-screen). Logic inverted:
  2D is left untouched by default; only frames classified as dialogue (rows 12-15 covered across
  >=24/30 cells AND rows 0-9 <70% covered) are shrunk, bottom-anchored. Simulated on dumps 1-9:
  only the two dialogue dumps (6, 9) classify as dialogue.
- Dumps 10-14 (Jinako dialogue, dungeon x3, battle). Battle has ~100 32x32 tiles and rows 12-15
  covered 23-25/30; dialogue boxes cover 30/30 in rows 11-16. Build 10 requires >= 29.
- NOTE: PPSSPP savestates contain RAM, i.e. the patch code at load time. Loading an older state
  runs the old build. Always boot fresh when testing a new EBOOT.
- Dump 15 (Kiara): six untextured 160x136 quads tile the whole screen (a colour tint) and made the
  dialogue look like full-screen UI. Build 11 ignores any single draw >= 1/8 of the screen for
  coverage. tools/classify_dumps.py replays the detection; all 15 dumps classify correctly.
- Dump 16 (Sakura, flickering) classifies as dialogue, so the flicker came from *when* frames were
  classified: colour clears also happen in off-screen targets the fbp tracking can miss, which
  classified half-drawn frames. Build 12 classifies once per displayed frame by hooking libgu's
  three jal sceDisplaySetFrameBuf (0x089961E4, 0x089962AC, 0x089967E8) and resets fbp there.
- Dump 17 (flicker, build 12): frame classifies as dialogue but nothing was adjusted -> the
  patch thought it was still drawing off-screen. The game returns to the display by starting a
  new GE list (libgu start 0x08995C68, re-emits the context draw buffer), not via
  sceGuDrawBufferList. Build 13 hooks the 4 calls to it (reset fbp to display) and the single
  sceGuDrawBuffer call (0x089962CC at 0x088E2D40).
- Dumps 18-19 (build 13, still flickering): both frames classify as dialogue offline but were left
  untouched in-game -> the in-game state differs from the offline model. Build 14 adds a debug
  channel: at the first 2D draw of each frame the patch writes 3 GE NOPs (0xA..., 0xB..., 0xC...)
  with fbp/on_display/mode/switch/last result, bottom-row min, tile count and top coverage;
  tools/gedump.py prints them as "DBG".
- Space: hook code hit the 0x08B70000 limit. Zero-initialised variables now live in 184 bytes of
  engine assert path strings at 0x089BE420 (no relocations there, zeroed by build.py); the clear
  hook and frame_3d flag were removed (unused since build 8).
- Dumps 20-24 (build 14 debug NOPs): mode = dialogue, classification stable (switch 0), but the
  patch believed it was still on an off-screen target (fbp 0xD6000) when the UI was drawn.
  The return to the display (GE seq: 3E/3F proj, 3C/3D view, 42-46 viewport, D2/9D/9C, D4/D5,
  15/16, 9E/9F, 4C/4D) is written directly by game code (its own GE command helpers around
  0x0896B3xx), not through libgu. Build 15 reads FBP (0x9C) commands from the current display
  list since the last hook call instead (skipping sceGuGetMemory BASE+JUMP blocks); the
  DrawBufferList/list-start/DrawBuffer call-site hooks and ie2d texture tracking were removed.
- Dumps 25-27 (speaker change): captured frames are correct (DBG A00012: on display, dialogue mode,
  last = dialogue). The flicker is the box/portrait swap between speakers making a few frames not
  look like dialogue. Build 16: leaving dialogue needs 20 frames unless the screen is clearly
  full-screen UI (top coverage >= 70%), then 2. Debug NOP channel removed again (space).
- Dead End screen (build 16): a black full-screen backdrop drawn behind the dialogue box was shrunk
  with the box, leaving a band of the previous scene at the top. Build 17: single draws >= 1/8 of
  the screen are never shrunk (and never counted).

## Build 18 (diagnostic)
- Report on build 17: flicker when the speaking character changes. Dump 28 was a full-screen
  narration panel (15 full-height strips + text, top=300): correctly left untouched; no flicker
  frame captured. The large draws in dialogue dumps are only the 6x 160x136 untextured tints, so
  build 17's "never shrink large draws" rule does not touch portraits.
- Leaving dialogue mode without clear full-screen UI now waits 45 frames (was 20).
- Debug NOPs are back (real GE NOPs, command 0x00): payload 0xA = last 20 frames of the dialogue
  test, 0xB = full_ui/switch/bottom_ok/top, 0xC = box tiles. `tools/gedump.py` decodes them, so a
  dump taken during a flicker shows which test failed and for how long.
- Lesson: debug words must use command 0x00; 0x0A/0x0B/0x0C are CALL/RET/END.
- Freed space: removed the untextured full-screen check in ccc43_draw (covered by the 1/8 rule).

## Build 19 (diagnostic)
- Dumps 29-34 (build 17, dungeon dialogue with Gilgamesh) are all stable dialogue frames
  (bottom 30x4, top 76-87, tiles 89-91 after un-shrinking): the flicker frame itself is not captured.
- Measured from the user's screenshots: dialogue text is 0.76x the height of the stretched
  dungeon "NEXT" bar text, as designed; the dungeon HUD (stats, floor, minimap) is not shrunk in
  dialogue mode either, so dialogue box and HUD now differ in proportions in the same frame.
- Every frame now also carries NOP 0xD: number of mode switches so far plus the test history at the
  last switch. A dump taken any time after a flicker shows whether the mode actually switched; if
  the count did not change, the stretched frame came from render-target tracking (on_display), not
  from the classifier.
- Space: removed ccc43_enabled and turned ccc43_full_ui into the zero-initialised ccc43_dialogue
  (no .data section any more); dropped the tile-count NOP (tiles_ok is a bit in NOP 0xB).

## Build 20: narration transitions, dungeon HUD correction
- Build 19 dumps 35-38: the mode counter went 33 -> 35 between two dialogue frames and the
  history at the last switch was ...0000000011, i.e. the scene left dialogue for >= 10 frames.
  Dumps 30/37 show why: narration lines (full-screen panel of 17 full-height strips, text typing
  out) sit between the characters' lines. The "flicker" is the box and portrait drawn stretched
  while the panel fades in/out over them.
- Dialogue test is now: bottom rows covered, 40 <= box tiles < 150, and (top < 210 or >= 8
  full-height strips). So a panel fading over a box keeps dialogue mode, and full-height strips
  are never shrunk. Entering dialogue takes 1 frame, leaving it 12 (1 when a panel/menu covers
  the screen).
- New MODE_HUD: perspective frame, top < 210, <= 2 draws crossing y=136 and no overlap of grid rows
  8 and 9 (nothing spans the middle). Each draw is shrunk towards the edge its centre is nearest
  to (pivot 0 or 272). Dungeon (dumps 11/13) -> HUD; battle (4, 12, 14) stays untouched.
- Code space: functions marked TEXT2 go over 1520 bytes of CRI FS error strings at 0x08A21B18
  (identical in JP and EN, no relocations inside). tools/ge3d.py lists transformed draws with
  their screen-space bbox (written while looking for the HUD: it is through-mode 2D).

## Build 21
- HUD after a menu closes: switch full -> HUD after 2 frames (was 6); the user saw a short stretched flash.

## Build 22: battle HUD
- Battle dumps 40-43 (build 21: mode full): HP bars across the top, a large command/card grid
  (y 60-260) on the right, a cluster bottom-left, banners across the middle (43). Result grid (44)
  covers 86%.
- HUD frames are now any perspective frame with < 70% 2D coverage and no narration panel.
  Separable layouts (nothing across y=136: dungeon) keep per-draw edge anchoring (MODE_HUD);
  otherwise MODE_HUDC shrinks the whole layer around y=136 (scissors too).
- Tried and rejected (simulated on the dumps): grouping draws by the connected run / connected
  component of the previous frame's 16px grid. Battle elements touch each other in the grid, so
  components merge (top band + command grid) or one panel gets two pivots and tears apart.

## Build 23
- User preferred the battle HUD stretched (as drawn): non-separable HUD frames go to MODE_FULL again.
  MODE_HUDC code stays (unused) in case it is wanted later.

# Decompilation

## Session 4: matching build (2026-11-25)
- Relocations: the PRX has 10 relocation sections (one per relocated section), not just the
  text one: 31145 J26, 8648 HI16, 10737 LO16 and 23079 32-bit words (vtables, pointer tables;
  all land inside the module). `tools/relocate.py` applies them PPSSPP-style (HI16 completed by
  the next LO16) and undoes them; round trip is exact.
- Sections (names stripped, flags only): .text 0x000000-0x1A27AC; 22 import stub sections
  0x1A27AC-0x1A2DFC; small data (ctors/dtors, lib.ent/stub, NIDs, sceModuleInfo at 0x1A3170)
  to 0x1A36A0; .rodata 0x1A36A0 (0x7FD90); .data 0x223430 (0x6030); small data 0x229460-0x2295E8;
  .bss 0x229600 (0x141F04, starts on a 0x40 boundary).
- splat (psp platform) on the relocated image: 6844 functions, 16530 data labels, 3769 jump-table
  / handler labels. GNU as lacks VFPU (1771 instructions) and re-encodes NaN constants, so those
  become .word. SJIS strings must not be guessed as text (re-encoding changes their length).
  Result: assembling asm/ and undoing the relocations gives bin/jp_dump.bin byte for byte.

## Compiler fingerprint (resolved in session 6: SNC)
- Game code 0x08804000-~0x0896E000 (IePSPlib + game): many branch-likely instructions, and none of
  the Allegrex-only instructions (ext/ins, min/max, seb/seh, movz/movn, clz) that the libraries use.
  EABI calls (5th+ args in $t0-$t3), prologues scheduled into the body, `move` encoded as `or`,
  small constants via `ori`.
- CRI middleware 0x0896E000-0x08988000 ("Append: GCC3003 SCE06060010"), libm/libc and libgu
  0x08988000-0x089A67AC: ext/ins/min/max/seb/movz all present (an Allegrex-aware GCC).
- So the game was built with a different compiler or flags than the SDK libraries. Candidates:
  SN Systems SNC (ProDG for PSP), or SCE's GCC without Allegrex tuning. Next: compare idioms
  (switch tables, float compares, multiply-by-constant, C++ EH tables / ehlabel usage) with known
  SNC and psp-gcc output.

## Session 5: naming libgu
- `tools/match_libgu.py` names libgu functions by the GE commands they emit, against pspsdk's
  open-source libgu (BSD, used only as a reference: clone pspdev/pspsdk, pass src/gu). 28 new
  names (sceGuTexFunc, sceGuBlendFunc, sceGuOffset, sceGuFog, ...). Unique matches only; internal
  helpers that emit the same commands as their public wrapper keep their existing names.
- splat parses `key:value` pairs inside symbol_addrs.txt comments: keep notes out of them.
- 0x08995C68 calls many state setters once (sceGuInit/sceGuStart-like); to confirm.

## Session 6: compiler = SN Systems SNC 1.2.7503.0 -O2
- decomp.me offers three PSP compilers: MWCC (CodeWarrior) 3.0.1 builds, psp-gcc 3.3.3
  (allegrex-2.2.1-psp-1.3.1) and "SN 1.2.7503.0" (SNC). Compiled the same C with each:
  - func_08804018 (two calls, an unsigned char arg): SNC -O2 reproduces all 16 instructions,
    including the schedule (sw s0 / andi s0 / li a0 / sw ra before the jal). GCC orders the
    prologue and the andi differently; MWCC uses a different frame layout (ra at 0xC) and nops.
  - func_088046EC (loop with a branch-likely): exact match with SNC -O2 once the counter is
    `unsigned` (that decides the beql operand order) and the table is read through the global
    each time (register allocation).
- Also consistent with the C++ runtime strings ("a pure virtual function was called"), which
  are not GCC's.
- Matched C is in src/ (not linked yet). SNC is not freely available: decompiling is done on
  decomp.me for now. Next: a way to compile C into the build (decomp.me export, or keep the
  matched C as reference while the build links the asm).

## Session 7: C++ mode, matching workflow
- The game is compiled as C++: SNC needs `-Xc=cp` (decomp.me's SNC has no language selector;
  `-Xc=cp` is SNC's own switch). func_088E7408 only matches in C++ mode (branch delay slot
  filled differently in C). Matched code declares everything `extern "C"` so names are not
  mangled and match splat's names.
- Workflow (decomp.me sits behind Cloudflare's bot check, so no scripted API access from the
  workspace; the built-in browser pane on the user's PC works):
  1. `python3 tools/target.py FUNC` -> the function's instructions (labels as offsets).
  2. In a decomp.me page in the browser pane, inject tools/match_harness.js, then
     `await ccMatch(target, [src1, src2, ...])` compiles each variant with SNC and compares
     after normalising both syntaxes (pseudo-ops, register names, number formats, branch
     offsets; symbol names must match). Target assembly stays in the page; decomp.me only
     stores one scratch holding a dummy function.
  3. `python3 tools/verify_js.py` emits a snippet that re-checks every src/*.cpp.
- Matched so far: func_08804018, func_088046EC, func_088E7408 (scratch-buffer fit check),
  Text_Measure (0x088BA4D8).
- Session 8: 13 more small ie2d functions matched (0x088E0DB0-0x088E1704). Lessons: access
  fields through structs, not `p + offset` casts (SNC folds casts into an extra addiu);
  computing a base pointer in its own statement changes the schedule (func_088E1704).
  Open: func_088E12E4 (returns 1 for state 1..3; the original tests >0, then <0, then ==0
  separately: switch-like, not reproduced yet).
- Session 8b: memory helpers matched: operator new/new[] (func_088E1994/19DC: heap 3,
  16-byte aligned, file/line tags), operator delete/delete[] (func_088E1B34/1B68),
  aligned alloc (func_088E1B9C), plus display-buffer setup and counters. func_0890E784 =
  heap alloc(heap, size, ?, align, file, line), func_0890E7CC = heap free.
  Open: func_088E2C74 (register allocation off by one: maybe an unused parameter).
- Session 9: Camera class around 0x088F2700: +0 dirty flags (1 = projection, 2 = view), +0x14 fov,
  +0x18/+0x1C near/far, +0x20/+0x30/+0x40 eye/at/up (Vec4). func_088F2B70 = projection matrix,
  func_088F2CE4 = view matrix. Open: the Vec4 setters (func_088F2C24/2C64/2CA4): the original
  computes &member before loading the source floats; plain struct assignment schedules it later.
- Session 10: medium functions. Struct copies compile to word-pair copy loops (func_088E14D0:
  128-byte entry copied as 16 x 8 bytes, counting down). Taking a pointer to an array member in
  its own statement changes the address arithmetic order. Classes keep the vtable pointer after
  the first members (EDG layout; func_088E10FC has it at +0x44). Open: func_088E1A24
  (new with a flag: the original spills size/file to the stack instead of saved registers,
  probably an inlined helper).
- Session 11: graphics helpers (light setup, a 32-entry matrix stack at D_08AAE900 with its
  pointer at D_08A29724, frame pacing on the vblank counter D_08A2974C). Loops over table
  entries match when the count is read into a local first. Open, register allocation only:
  func_088E3C04 (a2/a3 swapped), func_088E4048 (pool create, s4/s5), func_088E4118 (pool take),
  func_088E4210 (strip extension: addu operand order).
- Session 12: string-index loads in the path helpers only match as integer address arithmetic,
  `*(const char*)((int)p + i)` (gives `addu t, p, i`; `p[i]` gives `addu t, i, p`). Probably a
  macro in the original. Index math that stays unfolded (`(k*3+2)*4`) needs the index in its own
  local. Loops over the element group (480-byte elements at +0x88, count at +0x84) match with
  a local element pointer. `for (i = 0, e = table; ...)` fixes the register order of table scans.
  func_088E4210 (open last session) now matches with the same address idiom.
- Session 13: second id table D_08B68AD8 (resources, 16-byte slots: owner, id, ?, data).
  A getter that bounces -1 through the stack returns a 4-byte struct by value (func_088E523C;
  the matching setter spills its struct argument). Open: func_088E56F0 (resource release: the
  original reloads the pointer for the free call after a plain beq, as if it were `delete p`
  with an operator delete at func_0890C958), func_088E5A30 (load order of flags vs table).
- Session 14: 2D command queue (bump allocator func_088E73C4 over D_08A29770, commands
  {type, next, arg} appended per layer/priority by func_088E7448). Findings: a min written as a
  small inline helper (`if (a < b) return a; return b;`) gives the original's odd beqz/nop/b
  shape; a plain `if` gives bnel. Compare operand order flips with `unsigned` parameters
  (func_088E766C). An allocator that rereads its globals matched where the local-variable
  version did not (scheduling of the align mask).
- Local compiler: SNC 1.2.7503.0 (the build decomp.me uses, from github.com/decompme/compilers)
  runs under wibo on the user's machine (D:\CCC\tools, not in this repo). `tools/lm.py BATCH.py`
  builds a job (original words + symbol addresses), `tools/lmrun.py` compiles each candidate,
  resolves its relocations and compares exact words (about 0.1 s per compile). All matched
  functions in src/ re-verify byte-exact this way.
- Session 15 (local compiler): 6 of the 11 open functions fixed with many variants per run:
  the camera Vec4 setters match when Vec4 is {float x, y, z; int w} (the w copy is an lw);
  func_088E3C04 with the copy size held in an unsigned short; func_088E4118 with the null test
  and the empty test as separate early returns; func_088E5A30 with `flags & 2` taken into an int
  first. Still open: func_088E12E4, func_088E2C74, func_088E1A24, func_088E4048, func_088E56F0.
- Permuter: decomp-permuter runs with SNC (tools/permuter/, tools/permprep.py); score 0 = match.
  func_088E2C74 was a misread: the lag store is unconditional (0 when on time), now matched.
- Session 16 (local runner): model resource accessors around 0x088F5A40 (counts at +4/+8/+0xC,
  arrays of 32/48/96-byte entries at +0x10/+0x14/+0x18). Node searches match only as
  `return &m->e18[i]` without an element pointer local. A sign-extended low half compared to an
  id needs `(short)(unsigned int)(x & 0xFFFF)` to keep the andi. func_088F31CC (0x34 bytes) ends
  in a jal without a return: probably a split error, skipped.
- Session 17: open pattern: a value live across a call inside an `if` is spilled to the stack
  in the original (func_088FB4B8, func_088E1A24) where our builds use a saved register; other
  -O levels do not reproduce it. Queued for the permuter with func_088FB4EC, func_088FC820.
  lmrun accepts a first line `//FLAGS:...` to compile one candidate with other flags.
- Session 18: compiler flags differ by region. Non-leaf code from about 0x08900000 matches only
  with `-O2 -Xc=cp -Xsched=1` (an undocumented SNC switch that changes instruction scheduling;
  earlier code fails with it). Sources built that way start with a `//FLAGS:` line, which the
  runner honours; tools/lm.py now tries every candidate with both settings. Open in that region:
  func_0890776C, func_089078BC (one store/load swapped), func_089017EC.
- Session 19: system block at D_08A299D0 (func_0890B188) for UMD and utility dialogs. Functions
  that load v0 with a default and then `bnel` to the other value come from a local result
  variable (`int r = 0; ... if (x) r = 1; return r;`), not from `return x ? 1 : 0`.
- Session 20: SNC compiler intrinsics (from strings in pspcfe.exe): __builtin_allegrex_abs_s,
  _sqrt_s, _min, _max, _clz, _seb, _seh, _ext, _ins, _wsbh ... They must be declared before use
  (`extern "C" float __builtin_allegrex_abs_s(float);`). `sqrtf` is recognised directly; `bool`
  is not available with -Xc=cp (use unsigned char). Open: func_0890FAD4 (angle difference, last
  compare inverted), func_0890F454 (iterator kept in a stack slot), func_0890F158 (bare infinite loop
  without a frame).
- Session 21: tools/autogen.py drafts the simplest functions from their instruction shape
  (getters, setters, forwarders, flags, globals, constants, empty bodies); tools/lm.py +
  the runner check them and tools/autosave.py keeps only exact matches. First pass: 503 of
  520 drafts matched byte for byte. Their descriptions are generic; names come later.
- Session 22: tools/translate.py (branch-free leaf functions, 150 matched) and tools/translate2.py
  (forward branches and up to 3 calls, every path rendered as nested ifs with its own return;
  269 matched, plus 31 with inverted if/else order). Remaining failures: loops, stack locals,
  pointer arithmetic, register reads the translator cannot place, and ordering near-misses.
- Session 23: translator modes: structured if / if-else (no duplicated tails), swapped addu
  operands, typed call arguments with casts, member addresses as (char*)p + k, and a
  result-variable form (`int ret; ... return ret;`). Yields per extra mode are small (35-50).
  Remaining tiny functions: ~600 drafted near-misses, ~170 pointer arithmetic, ~100 loops,
  ~80 stack locals.
- Permuter results are collected with tools/permcollect.py and re-verified by the exact runner
  before saving (11/11 verified in the first pass). Lesson from func_089142A8: `ori rX, zero, 0`
  instead of `move rX, zero` comes from a constant held in an int local and passed as an argument.

## Session 24: libraries plan, names from ccc-tl
- The libraries (CRI 692 functions, libc/libm 133, libgu 125, rest 487; 1,437 total, 229,904 bytes)
  were built with SCE's Allegrex GCC ("GCC3003 SCE06060010"), not SNC. Matching them would need
  that GCC; the local SNC setup does not help, and decomp.me's psp-gcc 3.3.3 is a different build.
- Plan: identify and name them, keep them as asm in the matching build; the native port replaces
  them (libgu -> renderer, libc -> host libc, CRI -> own file system / audio).
- Names: memcpy_fast (64-byte aligned copy, the "GameMemcpy" of ccc-tl's hook.cpp, GPL-3.0, used
  only as a reference), Sound_PlayAt3 (ccc-tl: GamePlayAt3Audio), and 6 CRI FS functions named from
  the error strings they emit (criFs_FinalizeLibrary, criFs_BeginGroup, criFs_EndGroup,
  crifsdecomplayla_Create, criFsLoader_Create, criFsWriter_Create).
- ccc-tl/translation-tools is a useful reference: native/extra/*.cpp (EN patch code), hook.h
  (Text_Draw / Text_DrawFormatted prototypes), CccAsmPatcher.kt (commented patch points in the
  text engine), file-format readers (pak, cmp, txb, gim, gmo, mob2d) and the .dat script decoder.
- Library naming pass 2: 35 libc names (newlib-style: _impure_ptr at D_08A2BCA4, reent-based
  _malloc_r/_realloc_r/_free_r, vfprintf dispatching to _vfprintf_r or _vfiprintf_r, rand with
  the 1103515245/12345 LCG, strcasecmp via _ctype_ at D_08A265E0, plus non-standard itoa/strrev),
  26 CRI names inferred from their error messages (criFsBinder_*, criFsIo_*, criFsLoader_*,
  criFsStdio_*, criFsWriter_*, criCheap_*, criCs_*, criThread_*) and 16 libsas wrappers named after
  the __sceSas* imports they call.
  Deferred until they can be re-verified with SNC: abs (0x0898C678), sprintf (0x0898C56C),
  memset (0x0898D2BC), strstr (0x0898D68C). Matched sources call them, and SNC may treat the
  standard names as builtins.
- 0x0899EFF8-0x089A67AC is game code, not library: no Allegrex-only instructions, branch-likely
  everywhere, IePSPMemory.h asserts. These are SNC's template / inline instances (list clears,
  etc.) placed after the libraries. 374 functions, 30,644 bytes; progress.py and the generators
  now count them as game code.
- Sony's own psp-gcc (the one in the official SDK) is not publicly released; it is only in leaked
  SDK dumps, which this project does not use. The libraries stay as asm in the matching build.
- Library compiler version: crt0 (0x0896D71C) calls sceKernelSetCompilerVersion(0x00030306), i.e.
  GCC 3.3.6 from the compiler's __GNUC__ macros, and the CRI tag "GCC3003" reads as 3.3
  (major*1000+minor). CRI was built 2012-09-03 against SDK 6.6.0 ("SCE06060010";
  the game also calls sceKernelSetCompiledSdkVersion606). So: Sony psp-gcc 1.x on GCC 3.3.6. Caveat:
  crt0 sits in the SNC part, so the value could be SNC's GCC-compatibility macros; the CRI tag
  agrees independently. Sony's prebuilt libc/libgu may come from an older psp-gcc. Next test:
  decomp.me's psp-gcc 3.3.3 (same major, different patch level) on small CRI/libc functions.
- Correction: decomp.me offers Sony's psp-gcc 1.3.1 ("3.3.3+allegrex-2.2.1-psp-1.3.1") and 1.7.1
  ("3.3.3+allegrex-2.2.2-psp-1.7.1"); both are GCC 3.3.3. So the 0x030306 passed by crt0 is most likely
  SNC's GCC-compatibility version, not the library compiler. The CRI tag (3.3) fits both. Test plan: small
  CRI functions (built 2012, SDK 6.6.0: probably 1.7.1 or newer) and libc/libgu functions on both
  compilers with -O2 / -Os / -G0 variants.

## Session 25: CRI matches with Sony psp-gcc, in the workspace
- The user supplied decomp.me's psp-gcc 1.3.1 and 1.7.1 packages (Linux i386 binaries; kept in
  /tmp/pspgcc, never committed). 1.7.1 has only cc1/cc1plus, so tools/lmrun.py's gcc mode runs
  cc1(plus) and assembles with 1.3.1's psp-as. Flags `gcc171 -O2 -G0` match CRI; every match so far
  also matches with 1.3.1 (tools/gccverify.py), so the exact release is still open.
- libc is NOT GCC: strlen/strcmp/rand use `or` moves, `ori` constants and a2/a3 temporaries, i.e. SNC
  (SN's own libc). It can be matched with the local SNC setup like the game code.
- tools/gccmatch.py (LM_REGION=cri): drafts from autogen/translate/translate2 compiled with cc1plus
  (drafts are C++), exact word compare, matches saved to src/cri/*.cpp. tools/gccperm.py: statement
  permutations / field types for near misses.
- Generator changes for GCC (only with LM_REGION=cri): `j`/branches to alabels become local offsets,
  backward `b` to a shared tail is followed, and a call may take fewer arguments than the registers
  set before it (GCC hoists the arguments of cold error calls into delay slots); 64-bit getters and
  copies (lw v0/v1 pairs) by pattern.
- Result: 213 CRI functions matched in this session.
- Drafter (translate2) additions, all regions: stack locals (lNN, &lNN), calls through function
  pointers (jalr), do/while and while loops (registers carried around the loop become lvN
  variables; guard + do-while -> while; likely back-branches; break to the loop exit), movz/movn,
  min/max, seb/seh, ext/ins, mult/div, arrays of power-of-two-sized structs (base[i].fNN).
- decomp-permuter runs in the workspace with psp-gcc (tools/gccperm_run.py; compile script cc1
  -O2 -G0 + psp-as; this psp-as needs numeric register names in target.s).
- Session 25 status: 384 / 692 CRI functions matched. Hand drafts match ~70% for small functions,
  much less beyond ~40 instructions; the permuter (now run in the foreground in ~10 minute chunks: background jobs
  only advance while a command is running) converts some near misses. A few 1-2 instruction near
  misses (delay-slot filling, argument set-up before null checks) resist both and may need a newer
  psp-gcc release than 1.7.1.
- Own GCC 3.3.3 build (tools/gcc33/: public GNU source + small PSP patch: 16-byte stack alignment
  for EABI, plus build fixes for modern hosts). With -mabi=eabi -mips2 -mgas -msplit-addresses
  -mtune=r4000 it reproduces Sony 1.7.1 exactly on 264 / 384 matched CRI functions; the rest differ
  in instruction scheduling (Sony has its own Allegrex pipeline model, not yet reproduced).
- Sony 1.7.1 does have Allegrex patterns and builtins (__builtin_allegrex_ins/ext/min/max/...; insn
  names insv_allegrex, extzv_allegrex), but plain C never reaches them (the standard insv/extzv
  expanders are the unaligned-access ones), and __builtin_allegrex_ins generates wrong code
  (ins on the wrong register, no copy). CRI's `addu v0,a0; ins v0,zero,0,5` is the correct form:
  evidence for a later Sony release with that fixed, and that CRI's source uses the builtins.
- GCC 3.3.3 calibration (tools/gcc33): Sony's cc1 prints its scheduler decisions with
  -dR -fsched-verbose=4, which gave the Allegrex timing model directly: units memory / imuldiv /
  faddmul; load 3, store 3 (busy 3), mtc1/mfc1 3, mult 5, div 36, float add/mul/convert 4,
  float div/sqrt 30 (busy 28). Plus: 16-byte stack alignment, multiply cost 5 (same multiply vs
  shift-add choices for all constants 2..399), integer movz/movn, seb/seh, min/max, and a
  single-float EABI va_list. Result: identical to Sony 1.7.1 on 383/384 matched CRI functions (the
  last is a C++-to-C conversion artefact of the test) and on 1,457/1,460 random drafts.

## Session 26 — CRI with the calibrated GCC 3.3.3 (tools/gcc33)

- expmed.c patched so signed division by 2^n always uses the sra/srl/addu sequence (as Sony does).
- CRI modules were built with differing flags. Seen so far (recorded per file in the header):
  `-fno-strict-aliasing`, `-fno-cse-follow-jumps`, `-fno-if-conversion`, `-funroll-loops`.
  `-fno-cprop-registers` brings some null-check wrappers closer but has not produced a match yet.
- Working method: hand-draft from the asm, sweep statement orders (stores, argument set-up),
  then run tools/gccperm_run.py (it now takes the flags of the best draft from gccmatch.py).
- Known stubborn patterns: lock wrappers with a null check (criXxx + func_08984348), error calls
  whose a0/a2 set-up order differs, `addu` operand order of base+index (compute the address
  before the call to fix it).
- Big one: CRI's argument checks compile as if the condition went through a flag variable
  (`int bad = (p == 0); if (bad) { err(...); return -2; }`), probably a CRI check macro.
  Written that way, the a0/a2 set-up order, the copy of p to a saved register and the
  `beqz s0` all match. /tmp/cal/flagify.py rewrites drafts into that form.

## Session 27 — libgu

- libgu (0x08995B2C–0x089986A8) is Sony's own libgu, not pspsdk's: global state `GuState` at D_08AF2C84
  (ctx pointer at +0x48 = D_08AF2CCC, five 0xFC-byte contexts at +0x4C), hooks at D_08AF31BC, signal
  state at D_08AF2C54. Draft header: /tmp/gu/hdr2.py (field names in src/gu files).
- Built with the same newer Sony gcc as CRI: matches with gcc33 -frename-registers (gcc171 -frename-registers
  also matches the simple ones). `ins x,$0,0,n` for `& ~3` and `__builtin_allegrex_clz/min` need gcc33.
- Patterns: keep the context in a local (`GuCtx* c = gu;`) and send with an inline `sc(c, cmd, arg)`;
  store order follows source; `(cmd << 24) | arg`; `(((addr >> 24) & 0xf) << 16)` gives `ext`.
- Matrix uploads (guSetMatrix_internal, func_08997638) are inline asm with `lui/lwr` and must be wrapped in
  `.set push/.set noreorder ... .set pop` (the target has `j; nop` after the block). lmrun encodes
  lwl/lwr/swl/swr as words because psp-as 1.3.1 refuses them for allegrex.
- splat split jump-table targets into separate functions; symbols/merged_funcs.txt lists them and
  lm.func_words/progress.py merge them.
- gcc33 additions: Allegrex builtins (clz, clo, min, max, seb, seh); -frename-registers-keep (GCC 3.4 tie
  break) and -fpsp-agi (address interlock cost) were tried and do not help libgu.
- Open: ~19 libgu functions differ by register choice or `or` association order (target does
  `(hi | CMD) | width`, GCC 3.3 folds to `(hi | width) | CMD`). Best drafts: /tmp/gu/best_all.json.

## Session 27b — libgu/CRI patterns

- libgu: use macros, not inline functions, for `sendCommandi`/`sc` (gcc33 -fpsp-reassoc only sees the
  whole `(cmd << 24) | (x | y)` expression through a macro); load values into locals before a loop or before
  sending (`int w = G.f3C, h = G.f40;`), compute derived values (getExp) before the sends.
- Still open in libgu (11): float functions (Viewport, Fog, 08998040: FP register choice differs),
  0899829C/089976DC (register choice), CopyImage, 08995ED0, 08995C68, 08997B50, 08998544, 08997638
  (permuter can't assemble lwr targets).
- CRI: check callee prototypes in already-matched files (func_08980AC0 needed a 2-arg callee); 64-bit
  args skip odd registers; drafting straight from the asm works well for 150–300 byte functions.
- Near-miss drafts for CRI: /tmp/cri_best3.json (lost if /tmp is wiped; re-draft from the notes).
- func_089976DC matched with Sony gcc171 -frename-registers (not gcc33): try gcc171 on register-only near misses.
- Tried and rejected as general Sony behaviour: -fpsp-store-order (keep stores in source order; fixes
  08998544's store order but breaks 20 CRI and 23 libgu matches), -frename-registers-tick, -keep.

## Session 28 — libc/libm with SNC in the workspace

- SNC runs here through wibo (built from decompals/wibo source, 32-bit static build). Keep
  pspsnc.exe, its TMPDIR and the scratch dirs outside a crowded /tmp: wibo's case-insensitive
  lookups rescan the directory, which made compiles ~20 s; outside /tmp they take ~30 ms.
  `tools/gccmatch.py` accepts SNC flag sets (anything not starting with gcc), GCC_WORK sets the
  scratch base.
- The libc/libm is **newlib 1.9.0** compiled with SNC (`-O2`; sinf/cosf/tanf and
  `__ieee754_sqrt` need `-O5`). malloc was built with `-DMALLOC_ALIGNMENT=16`.
  `tools/newlib/`: build.sh (host cpp + stub headers + SNC), fingerprint.py (opcode-sequence
  pairing against unmatched functions), rename_match.py (renames callees/data from the target's
  relocations, then gccmatch checks the exact words).
- 0x0898C338 is `__errno` (was named `__getreent`; same code). SNC treats a call to a function
  named `__getreent` specially (different frame), so the old name broke every errno user.
- Varargs (printf, fprintf, vsnprintf, vfprintf) need SN's own stdarg.h: the frame offset comes
  from an intrinsic (`lui %hi(0x10)/addiu/andi 0xFFFF`), none of the builtin names in pspcfe work
  without it. Check the SDK include folder on the PC.
- Not yet: __ieee754_asinf (different source revision), _free_r / _realloc_r / malloc_extend_top
  (SN changes), the tail-call stubs at 0x089933C4..D8, the two abort-loops with a dead epilogue.

## Session 29 — speeding up game code

- `tools/twins/`: copy a matched function's source to opcode-identical unmatched ones, renaming
  symbols position by position (twins_shift.py also shifts struct offsets). 105 functions.
- `tools/m2c/`: m2c (`--valid-syntax`) drafts compile as-is. Two fixes matter for SNC:
  pointer arithmetic (m2c writes byte offsets `p + 0xC` on typed pointers, SNC scales them;
  m2cfix.py rewrites them as char-pointer adds) and a prototype context (mkctx.py: matched
  sources + m2c's own signatures) so calls get their real argument counts (constructors pass
  `this` on to the base call). Raw yield: ~20% at 8-20 instructions, ~6% at 21-150.
- Permuter on SNC here: `PERM_WORK=/opt/gperm/w PERM_COMPILE=tools/perm_compile_snc.sh
  PERM_CPP=1 PERM_WRAP=1 LM_REGION=game GCC_FLAGSETS="-O2 -Xc=cp" tools/gccperm_run.py
  best.json 3 85` — 49 of 82 drafts within 3 instructions solved at 85 s each.
- Permuter yield by starting diff: 1-3 → 49/82, 4-5 → 8/16, 6-8 → 0/11 (180 s each).
- 150-500 instructions: m2c gives clean drafts for 150/430 (no context; the prototype context
  clashes on these), but the few that compile are 80+ instructions off. Big functions need hand
  work; m2c output is only a starting point. Only 249 jalr in all game code: virtual calls are
  rare, so struct layouts matter more than class/vtable headers (168 vtables, 430 functions).

## Session 30 — the 272 smallest game functions (≤16 instructions)

- 241 of 271 matched (one, 0x088F31CC, was not small: `Camera_ApplyViewport` sat at 0x088F3200,
  mid-function; it now starts at 0x088F31CC. 0x08957828 was a 2-instruction loop plus the next
  function; 0x08957830 is now its own symbol).
- SNC dialects: `-Xc=cp` on a `.c` file is an older C++ without `bool`; a `.cpp` file (lmrun flag
  token `CPP`) is full C++ and reproduces every matched source tried. Use both.
- Pointer-to-member wrappers (50 at 0x089A....): PMF is `{short d; short i; void *f;}` passed by
  value; the wrapper copies it into two locals (`struct PMF x, y; x = v; y = v;` in the right
  order) and passes one. Generator: the s_pmf4 pattern (all decl/copy/pass orders).
- One function (0x0890776C) needs `-g`; debug info changes SNC's scheduling. Re-running 1,439 m2c
  drafts with -g matched none, so it is per-file, not global.
- 0x0896DAEC/0x0896DD98 are GCC-compiled runtime stubs (`.c`, psp-gcc flag sets).
- Left (30): register-allocation or delay-slot quirks the permuter could not fix in 150-220 s
  (e.g. 0x0883FE08's `ori v0,0` hoisted into the last bne, 0x08898674 loading into $a0,
  0x0887D160 comparing `7 < i` with 7 in a register, 0x088057F4 folding %lo into the store).
  tools/sdiff_snc.sh FUNC FILE [flags] shows target vs SNC output side by side.

## Session 31 — shape groups in the 17-50 tier

- Matching one function per group of opcode-identical unmatched functions, then tools/twins
  (+ twins_shift for different struct offsets/sizes), is the fastest lever: ~300 functions.
- C++ library-ish templates found so far: intrusive list clear(); pointer-to-member call
  `(o->*pm)()` (SNC expands inline: PMF {short d; short i; void *f}); PMF setter keeping the
  previous value; create-on-demand singletons (`new T` written out: alloc, null check, ctor);
  deleting destructors (vtable at +0x44, base dtor func_0890F004(this,0), delete func_088E1B34).
- list<T>::push_back (0x08866xxx-0x0886Axxx): iterator `struct It { NB *p; It(NB*); It(const
  It&); NB *node() const; }` — the user copy ctor is what makes SNC pass it by address and keep
  &pos in $s0; `It insert(It pos, const T &x){ n = ::operator new(sizeof(Node<T>)); new
  (&n->v) T(x); NB *p = pos.node(); NB *q = p->prev; ...; return It(n); }`. Generator: g21
  pattern (params, negative checks, item layout and list offset read from the asm).
- Debug operator new: func_0890E7A8(pool=func_088E1918(3), 4, 2, size, __FILE__, __LINE__).
- Still unexplained: functions that keep an argument on the stack across a call instead of in
  $s0 (_free_r, 0x088981A8, 0x08956E78, 0x088FB4B8, 0x08910808, 0x08890BCC, 0x088074F0). Not an
  SNC -X option (all 105 swept at 0-3), not -g, not inline new/delete as tried so far.
- Session 32: idiom generators. Deleting destructors (`if (t) { vtable store; member dtors
  with flag 2; base dtor; if (f & 1) delete }`) and singleton creators/teardowns are emitted
  straight from their instruction pattern (30 + 10 matches). Virtual calls through the
  {short d; short i; fn} entries at vptr +0x44 match as real C++ virtuals: the class that
  declares them starts with 0x44 bytes of data, so EDG puts the vptr there; the first entry
  (+8) is the deleting destructor, so `delete D` on such a class calls it with 3.
  Stack-spill recipe (part of the open session-17 pattern): the debug-pool `new` family
  (func_0896C250 and twins) matches once the null result is held in a 4-byte class built from
  a pointer variable (`A *z = 0; R r(z); ... A *res = r.p; if (m) res = new (m) A;`); SNC keeps
  such an object on the stack and reloads it. The pool-delete and destructor spills
  (func_088FB4B8, func_08956E78, func_08890BCC, func_08910808, func_088981A8) are still open
  (closest: `if (p) { R r(p); ... }`, 2 instructions off). -Xc+=exceptions is accepted but
  changes nothing here.
  Permuter on a Linux PC: tools/permuter/permbundle.py builds jobs from the saved best drafts
  (325 SNC jobs at 30 or fewer differing instructions); tools/permuter/linux/ has setup,
  compile (per-job mode from flags.txt), run_all and collect scripts.
  Dead-loop tails: 19 functions end in an unreachable `b .; nop` that splat split off as its own
  8-byte function. It comes from EDG's `delete p` inside `if (p) { ... }` (the duplicate null
  check is folded away and leaves the loop). Those tails are now merged into their parents
  (symbols/merged_funcs.txt). The singleton teardowns match with a real `delete D`; two earlier
  "matches" (func_0880F730, func_088942AC) never produced the tail and were taken back out of
  src/ (2 instructions off). func_08911C9C still needs the construct.
  func_088942AC (Number_Delete) came back in 32d1bb07 without the tail; it now matches in full with
  `delete` through an inline getter that repeats the null check, like CharaAnimPaks_Release.
  More of the spill pattern: a value kept on the stack across a call is often a pointer held
  in a 4-byte wrapper object (`template<class T> struct R { T *p; R(T *q) : p(q) {} };`).
  Matched with it: func_0889A6B4 (`R r(&s->m50)`), func_08910808 (`R<S> r(s)` inside the if),
  func_08956E78 (deleting destructor with pool delete: `if (f & 1) { R<T> r(t); ... r.p }`).
  Still open: func_088FB4B8 (2 off: SNC copies the parameter before the test), func_08890BCC,
  func_088981A8 (the 8-byte copy at +0x310 is scheduled differently).
  A null-checked pointer to a member (`X *x = get(); if (x) { Sub *s = &x->s; if (s) ... }`)
  keeps both checks (func_0896B468/func_0896B4F8).
  Equality compares (beq/bne) put their operands in an order that depends on signedness:
  func_0889E9D4 and func_089497F8 were one swapped `beq` away until the compared values were
  made unsigned. m2c drafts often drop unused leading parameters (it numbers them by register,
  so a list starting at arg1 means arg0 exists) and step typed pointers by bytes
  (`s32 *p; p += 4`); /opt-side fixer m2cfix2 applies both.
  Speed: SNC leaves temp files in TMPDIR (SNC*_0.s/.B) and wibo rescans that folder on every
  file lookup. After a day of runs /opt/snct held 328k files and each compile took 2.5 s
  instead of 0.04 s. Clean it regularly (the rerun loop now does: find -mmin +2 -delete).
- Session 33: Ghidra with kotcrab/ghidra-allegrex (12.2, headless in WSL on the user's PC;
  scripts in D:\CCC\ghidra_in\scripts: ImportFuncs, SetOpts, ApplyProtos, ExportDecomp).
  Raw image loaded with BinaryLoader at 0x08804000, functions created from the splat list, our
  matched prototypes applied before analysis, "Decompiler Parameter ID" on. Its C, converted
  (types, xxRamADDR/DAT_/s_*_ADDR -> our symbols, address constants -> symbols, callees
  unprototyped in C mode or variadic in C++ mode), matched about 120 functions outright and gave
  ~300 drafts within 20 instructions. Rules that came out of the near-misses:
  * for loops: Ghidra and m2c both write `if (0 < n) do ... while (i < n)`; the original guard
    compares the counter (`if (i < n)`), which is what a for loop gives.
  * signedness: most 1-3 instruction misses are lb/lbu, lh/lhu, slti/sltiu or blez/beqz, i.e. the
    type inside a cast; flip casts one at a time.
  * zero in a local: `ori rX, $zero, 0` (instead of `move rX, $zero`) means the 0 came from a
    variable: `int r = 0; ... return r;` or a local passed as a call argument. This also fixes
    the "argument registers loaded in the wrong order" misses.
  The C++ mutation search (/opt/game/exp/mutperm.py: operand swaps, sign flips, cast flips,
  statement/declaration reordering, the rules above) scores mutants with the exact matcher.

## Session 34 — families, offset twins, converter fixes

- **Families first.** `tools/twins/families.py` ranks unmatched opcode-identical families by total size
  (idea from lbp-psp-decomp's lbpfamilies.py, CC0). Matching the head by hand and running the twins pass
  gave whole families at once: list-walk flag setters (088DC08C, 5), flag set/clear through a base-class
  pointer (0896B4B8, 5), two-check predicates (0895B354, 5), slot-array state checks (088BB550, 4),
  string-table lookups (08824EB0, 4).
- **Twins that differ in layout.** `twins_imm.py` now substitutes load/store offsets too (they were
  dropped with the register), and `padfix.py` grows/shrinks struct padding by the offset difference (with
  and without compensating the next pad) and swaps literals one occurrence at a time. 15 more twins.
  `tools/twins/run_all.sh` runs all of it.
- **Base-class pointer null check:** `struct D : X, B {}` with `X` 0x160 bytes; `B *b = d; if (b) ...`
  gives the `beqz a0; addiu a0,a0,0x160; beqz a0` pair (the second test is the compiler's own).
- **bool result truncated at a join** (`andi s0,s0,0xFF` reached from both paths), -Xc=cp:
  `u8 r = (cond1 || cond2) ? 1 : 0;`.
- **Global reached through a pointer**: `char **t = &D; ... *t` reproduces `lui` before the index math
  when the plain global load is scheduled too early (08824EB0).
- **Converter (gh2c):** Ghidra's array-pointer casts `(undefined1 (*) [12])` made the call scanner declare
  `int undefined1();`, which broke every draft using that type (about 160 drafts); casts now become
  `(void *)`, partial-field accesses `x._3_1_` become byte loads, globals used as `*G` or `G[i]` are
  declared as pointers.
- **Performance trap:** a loop-guard regex with nested quantifiers (`(?:[^{};]*;\s*)*`) backtracked
  exponentially on long functions and stalled a whole Ghidra pass; keep repeated groups unambiguous.
- Permuter yield by starting distance (bundles 1-2): 1-10 instructions off 20-60% exact, 11-20 off 12%,
  21+ off 8%. Every exact result is re-verified (the permuter ignores relocations).

## Session 34b — no comments

(Changed on 2026-12-24: short `//` comments are allowed, see READABILITY.md.)

- Owner's rule: no comments in sources or tools, ever. The compiler/flags header of each source moved to
  `symbols/matches.tsv` (path, address, compiler, flags); `tools/matches.py` reads it, `tools/save.py`
  adds new matches, `tools/gccmatch.py` strips comments from what it writes, `tools/verify_src.py`
  re-checks every source. All sources were re-verified after the comments were removed.

## Session 35 — naming pass 1: memory, text, pak, tasks, script VM

- **SNC treats any function whose name contains "alloc" (any case) as an allocator** and changes the
  caller's code (register allocation around the returned pointer). Renaming the game's allocator
  `Mem_Alloc` broke 74 matched callers; `Mem_New` (or any name without "alloc") keeps them. Since
  every caller matches with a neutral name, the original allocator's name did not contain "alloc".
  Never put "alloc" in a name unless a match needs it.
- **Script VM.** The `.dat` scripts (format decoded by ccc-tl's DatParser) run on a bytecode VM:
  every instruction starts with a word whose low byte is the opcode group and second byte the opcode.
  `g_ScriptOpGroups` (0x08A2A254) holds one handler per group (64 slots, the same groups ccc-tl
  parses: 00-05, 0C-1C, 1E-26, 28, 29, 30-33, 35-37); each handler is a switch over the opcode and
  returns 0 to stop. Context: +0x08 current pc, +0x0C entry, +0x14 pending call, +0x78/+0x7C
  sub-script count/array (0xE0 bytes each). `Script_Run`/`Script_RunAt`/`Script_Update`/
  `Script_UpdateSub` are the loops; `Script_Arg` resolves an argument (values above 0x7FFFFF00 are
  variable-block references). Group names follow what ccc-tl's parser decodes for them (Flow =
  if/goto/call/return, Vars, Sound = bgm/voice, Save = flags, Proc = update/render steps, Pak,
  RenderTask, Motion, Game = choices/progress, Field, Money, Event); the others keep their number.
- **Memory:** `Heap_Get(i)` returns one of seven heaps; `Mem_New(size)` allocates from heap 3 with the
  source file and line (debug allocator), `Mem_Free` frees there.
- **Text:** `Font_Init` loads font.txb/ruby.txb into texture slots 0x20/0x21 and kanzi.bin/ruby.bin
  glyph maps into three font objects (two 16x16, ruby 9x9); `Text_Parse` is the markup parser that
  the draw and measure functions share (name placeholders, item text).
- **Pak streaming:** `Pak_Request(name, ...)` queues `pack/<name>.pak` (or `.cmp`), `Pak_Release`
  drops it. Every menu screen has the same pair (`pack/equip`, `pack/shop`...).
- **Screens are C++ objects driven by member-function-pointer states:** `Task_SetState(task, pmf, flag)`
  switches the state function, `Task_SetPhase` sets the step counter inside a state.
- **Module order.** The executable is laid out by source module, and the data paths each function
  references show what the module is: characters/models (0x08805-0x08820), parameter tables
  (0x08823), battle (0x08833-0x08860), menu screens in roughly alphabetical order
  (0x08871 advice ... 0x088B6 tutorial), dungeon UI (0x088BD-0x088D5), events (0x088D7-0x088DB),
  field gimmicks (0x088DB-0x088DF), the IePSPlib engine (0x088E0-0x08918: memory, 2D, text,
  textures, files, sound, save), the script VM (0x0891A-0x0893F), field/dungeon runtime
  (0x08959-0x0896A), main.cpp (0x0896C), then the libraries.

## Session 35b — how the names were found

- **Script opcodes as a Rosetta stone.** ccc-tl's `.dat` decoder names many opcodes
  (`pak.loadPakFileAsync`, `save.flagSection.readField`, `proc.updateAnimations`,
  `choice.prepare`...). Each group handler is one switch; reading which functions each case calls
  (/opt/game/exp/opmap.py) and joining that with the decoder's names gave Flag_Get/Set, Var_Get/Set,
  Pak_PendingCount, TexBank_Free, the per-frame Proc_* steps, the dialog yes/no result, and the
  open/is-done pair of every screen a script can open (the script polls `X_IsDone` until the screen has closed).
- **Translation patch points.** ccc-tl's EBOOT patches give file offsets with comments (dialog box
  width, backlog, choice spacing, ruby, name entry); the functions containing them got their names.
- **Data paths.** Strings each function references named the screens' asset loaders and pak
  functions and the parameter tables, and produced the module map (docs/MODULES.md).
- **Standard names are safe** when the source declares the function: sprintf, memset, abs, strstr,
  __vec_new/__vec_delete all kept every caller matching. Only names containing "alloc" change code.
- 264 game functions named so far; docs/ENGINE.md collects what they show about the game's structure.

## Session 35c — platform boundary

- docs/PLATFORM.md lists the system services the game imports and who calls them (game code, CRI or
  the other libraries). Most file and disc access goes through CRI; audio output through libsas;
  the game calls the save utility, MPEG/ATRAC and the controller itself.

## Session 36 — clean rewrites beat permuter drafts

- Most permuter "near misses" with a handful of diffs had a wrong struct offset, a wrong signedness
  or a wrong argument order baked into the Ghidra/m2c draft. The permuter cannot fix those; reading
  the asm and writing the function again with real structs matched them in one or two tries.
- `addiu rX, base, off` followed by `lw rY, small(rX)` (often in a delay slot) is a local pointer to a
  sub-struct: `Sub *s = &o->sub; ... s->field`. Writing `o->sub.field` folds the offsets.
- Indexing with a value that was just stored (`p->idx = 0; p->cur = o->k[p->idx].v`) is not the
  source; a block-scoped `Key *k = o->k; p->cur = k->v;` is.
- The state library at 0x089A0000 is a template property type: `Set(const T &v)` compares field by
  field through an inline `operator==` and an inline `operator!=` that negates it, then assigns
  through a local `T *c = &cur`. Byte pairs are copied through `signed char` temporaries. Ctors copy a
  static null member-function pointer twice and zero the rest. Generators for both are in this
  session's history (field list in, source out) and matched every instance.
- Destructors of classes with a second base at 0x48 null-check `&this->base2` before resetting its
  vtable: an inline `Iface_Dtor(Iface *i) { if (i) i->vt = ...; }` called with `&s->i` in C++ mode.
- tools/prune.py drops unused typedefs, macros and prototypes from saved drafts; save.py now runs
  it on every new file.
- Unreachable `b .; nop` tails after some functions (symbols/merged_funcs.txt) come with virtual
  `delete`; a direct call to a non-virtual deleting destructor does not produce them.
  A repeated null check with a dead else also produces them, see docs/MATCHING.md.
- Shared headers start in include/game/. save.h holds `Save` (g_Save: play time, config, chapter,
  money, the three names, language, 0x180 inventory slots, servant data, per-character bit tables)
  and `GameState` (g_GameState: system flags at +4, current area at +0x1C). Offsets were checked
  with SNC. tools/fieldmap.py lists every offset a global is accessed at, with the access widths
  and the functions using it; that is how the unknown fields get found.

## Session 37 — shared headers

- include/game/ now has save.h, types.h, task.h, battle.h, layout.h, actor.h and funcs.h. The matcher
  inlines `#include "game/..."` before compiling. Offsets were checked with SNC; unknown fields are
  named by offset.
- In C++ mode Task is a real class: 0x44 bytes of data, then the vtable pointer, then virtual
  ~Task/Update/Draw at vtable +0x8/+0x10/+0x18. Classes derive with TASK_BEGIN(Name).
- Battle (0x45C, g_Battle): units[4] at +0xF4 read through Battle_UnitAt (bounds-checked, takes the
  decayed array, which keeps the `addiu base, 0xF4`), side[2] (0x10C each) at +0x104 with the six
  turn commands and their used flags, the turn's action queue at +0x408 indexed by +0x324.
- Calls to Sound_PlaySeIndex whose flag argument is set before the index were written with the flag
  in a local (`int on = 1;`); a constant puts the index first.
- psp-autodecomp (same pspsnc 1.2.7503.0) documents three hardwired differences to later SNC builds:
  branch-likely use, mul.s operand order, FPU register order; and that s-register choice depends on
  the functions compiled before it in the same file. Near misses of those kinds are not worth
  grinding by hand.

## Session 38 — SN documentation and SN's libc

- The ProDG for PSP compiler manual: register allocation is interprocedural (callees in the same
  file are allocated first and the caller uses what they leave free), which is why s-register
  choices drift when a function is compiled alone. Optimisation controls (sched, reg, xopt, ...)
  can be set per function with `#pragma control name=value` and `%push`/`%pop`; a pragma cannot
  raise an O-group control above the command line unless `flex` allows it. Only scalar locals whose
  address is never taken are register candidates.
- SN's own libc.a (newlib-based, objects with symbols and relocations) gives exact names: 17
  unmatched library functions are word-for-word identical to its objects (relocations masked).
  Named from it: _mbtowc_r, strround, fftoa, add_separators, _vfwrite (vfprintf's static copy),
  _vfwrite_vfi (vfiprintf's static copy), malloc_extend_top, data _ctype_. strround, fftoa and
  add_separators are SN's own printf code, not newlib's.
- SN's ctype is C++: strcasecmp/strncasecmp match as `.cpp` with `tolower` an inline function
  `if (isupper(c)) return c + 32; return c;` (the macro forms give 43 of 46 instructions).
- Varargs: SN's stdarg.h (ProDG for PSP 1.4.1, whose pspsnc/pspcfe/pspcor are byte-identical to
  ours) is `typedef char *va_list; extern char *__va_funcx(int, va_list, ...);` with
  `va_start(ap, N)` = `ap = __va_funcx(2, (char *)&N)`, `va_arg(ap, T)` =
  `(*((T *)__va_funcx(3, ap, ((T *)0))))`, `va_end` = `((void)0)`. The compiler expands
  `__va_funcx`. printf, fprintf, sprintf match with it as plain C.
- SN's vfprintf is its own: it scans the format and calls _vfprintf_r if any conversion is
  E/G/L/e/f/g, otherwise the integer-only _vfiprintf_r.
- More names from SN's libm/libgcs/libsncpp: __ieee754_asinf, scalbnf, __umoddi3, __muldf3,
  __pack_f/__unpack_f/__pack_d/__unpack_d/__make_fp, the EDG runtime (__do_global_ctors, array
  new/delete helpers, __abort_execution, _pure_error_, ...). 0x08991E3C was misnamed _realloc_r:
  it is _memalign_r.
- tools/snperm.py: own permuter. Mutations: operand and statement swaps, declaration order, sign,
  flag locals, inverted ifs, `!= 0`. Score: missing or extra instructions dominate, then structural
  differences, then reordering, then registers. No result yet on 0884BB68 (300 s, raw 41).

## Session 39 — families, helpers, testing grounds

- Codex and Gemini worked on separate clones with docs/MATCHING.md and tools/bt.py, writing only to
  their own result folders; every result was re-verified here before commit (28 functions).
- tools/twins/families.py lists groups of unmatched functions with identical opcode sequences. Matching
  one member and generating the rest is the cheapest win: the 6 Euler-rotation helpers at 0x08947210-
  0x08947788 (identity, three axis rotations in each order, multiply, copy out) came from one template.
- Next families on that list (0x0886756C x5, 0x08867824 x5) are intrusive-list template code: iterator
  objects kept on the stack, an inline size() loop and erase with Mem_Free.
- The permuter on drafts 10-30 instructions off yields about 1 real match per 50 jobs; only feed it
  functions 1-5 off. It also reports false matches when only branch targets differ (func_088BB798,
  func_08987F38): always re-verify.
- Next workflow steps, by payoff: (1) fuzzy family finder (same shape, different offsets/constants or one
  extra call) feeding a template generator; (2) re-run Ghidra with pspsdk.gdt and our headers/prototypes
  for better drafts, then permuter only on drafts 1-5 instructions off (snperm scoring); (3) objdiff
  report with progress categories (game / libraries / VFPU) and a "named symbols only" tier for the port;
  (4) setup straight from the ISO (pycdlib + decryption) so helper clones need one command;
  (5) look at PSP static recompilers as a parallel route to a playable PC build.
- Other PSP decomps checked (HST, Tag Force 5, MHP2G) use MWCC, not SNC: ideas only. Tag Force 5 matches
  volatile game-state globals through a local pointer: worth a variant for the %lo-folding near misses.
- Sony PSP SDK 6.6.0 static libraries (reference only, never committed) compared word for word against the
  game (relocations masked): 52 library functions named, mostly libvfpu (sceVfpuMatrix4Rot*, quaternion,
  scalar atan/acos, sceVfpuMemcpy was memcpy_fast), libsndp (sceSs* sound player), libwave, libgu
  (sceGuStart, sceGupClear, sceGupDrawSprite...) and libsas. sceSasRevEVOL/Param/VON keep their pspsdk names:
  their code is identical to three SDK functions, so the object order would be needed to tell them apart.


## Session 40 — setup on current splat, verify environment

- splat 0.50 writes o32 register names by default while tools/build.py assembles with `-mabi=eabi`
  (where `$t0` is r12): the build gave 20075 differing words. ccc.yaml now sets `mips_abi_gpr: n32`.
- tools/verify_changed.py (and so collect.py) needs the SNC shell file sourced, not only CCC_SNCENV:
  without GCC_WORK it falls back to /opt/sncw9 and reports every candidate as "0 / N matched".
  collect.py also leaves a failing file in src/; only its exit code says so.
- func_088BB798 from perm5 is a real match (words compared directly: only the jal relocations differ).
  The other perm5 results were already in src/.
- fromtemplate.py output built on m2c drafts fails in C++ (`void *` arithmetic): retry those sections as
  plain C (func_088DCF04 matched that way after dropping one call and inverting one bit test).
- Near misses left: func_08912388 (SNC shuffles a0/a2 around a two-argument tail call in every form
  tried), func_0889CD98 (2 off, scheduling of the union byte store), func_088942AC (needs the
  `b .; nop` tail, but the destructor call is direct, not virtual).

## Session 40b — hand-matching from REMAINING.md (smallest first)

- 40 functions matched in four batches. What worked: jump-table switches with the cases in label order,
  a result variable when `v0` is set in a branch delay slot, a struct copy (`o->pos = *v`) for the
  `lwc1; mfc1; sw` copies, the 0x089A property template (func_089A2388) for its siblings, a 16-byte
  stack struct when the saved registers sit 0x10 higher than expected, and reading the branch target
  in the asm (func_08918B5C: one store was outside the `if`).
- The callee-spill pattern (values stored to the stack around calls instead of s-registers) comes from
  small holder objects (`template<class T> struct R { T *p; R(T *q) : p(q) {} }`, as in
  func_08910808). Holders get the stack slots right, but where the original reloads in a delay slot
  (func_088981A8 family, func_088B6AA4) it is still 6-16 off.
- Some originals re-materialise a global's `%hi` after a call where SNC here keeps it in s0
  (func_089564D0, func_08956594, func_0895644C, func_088C0FA4, func_088895B8). `volatile`, a struct
  wrapper and a local pointer all keep s0. Unsolved.
- In C a `static` clamp helper is not inlined (a call is emitted); the C++ template version is, but
  still does not match func_08856064 or func_088220EC.
- Near misses (diff count): func_08940968 2 (store order, C++ V3 copy ctor), func_08898828 2 (addu
  operand order, `move` vs `ori` zero), func_0891152C 2, func_0889CD98 2, func_0895AA60 3 (counter in
  t0, moved to v0 at the end), func_0880F730 3 and func_088942AC 2 (need the `b .` tail; 0880F730 is
  `delete[]` with a class operator delete), Flag_Get 9 (%lo not folded into the lw), func_088DB704 8,
  func_0895FA50 3, func_088981A8 6, func_08815014/08815060/08814E10/088150AC/088151D0/
  CharaRes_AllReady/0881516C 12-20 (register order only in the D_08B64450 search loops),
  Chunk_Find 13 (register order), func_088D6848 24, func_0894D620 12, func_088B6AA4 13,
  func_088FD0A0 15, func_0886D178 20, func_08825410 22, func_088B796C 17, func_08912388 9.

## Session 41 — look-alikes again, permuter driver

- Codex, Gemini and perm5 had nothing new. Look-alikes at 0.75: 8 matches after hand fixes (property-set
  calls, name-search loops, g_FieldObjLists loops); patterns added to MATCHING.md.
- The permuter ignores branch targets unless given `--no-ignore-branch-targets`: that is where the false
  matches (func_088BB798, func_08987F38) came from. Jobs whose target leaves out a merged `b .` tail
  (func_088942AC, func_0880F730) reach a zero that cannot verify.
- Permuter speed: 91% of an iteration is the compile; the old compile.sh spent half of it in helper processes
  (mktemp, realpath, cat, mv, rm). compile_fast.sh: 14 ms instead of 24 ms, identical objects.
- Bundle 5 was mostly far drafts: of 351 jobs only 27 started within 5 instructions, 64 were matched since,
  and the 6 named-function jobs never ran (run_all.sh only prepared func_* folders). tools/permuter/permrun.py
  replaces the fixed 10-240 minute rounds: it skips matched and far jobs, stops jobs that stall, and verifies.
- Since ccc.yaml uses n32 register names, target.s files for the permuter need numeric registers for the
  o32 assembler (`$t0` is r12 in n32, r8 in o32); permrun.py converts them.
- Permuter matches need a read before commit: func_0889CD98, func_088E56F0 and Chunk_Find had a `do {} while (0)`,
  a renamed alias pointer and empty `if (1) {}` blocks; the clean rewrites (keeping only the change that mattered)
  still match. func_08898828's only match reads an uninitialised variable (SNC fills it with `move rX, zero`);
  not committed, kept in D:\CCC\perm6\rejected. Same for func_088CA794 (its match depends on dead
  branches and a dummy label; no clean version reproduces the block order).
- Running the permuter next to hand matching: permrun at nice 10 with 10-12 jobs leaves the bt.py bursts room;
  the job count can be changed live through JOBS/permrun.n.

## Session 42 — gh2c for the new Ghidra pass

- tools/pipeline/gh2c.py and ghall2.py now run from the repo (paths from the repo root, GH_DIR / GH_SIGS_ALL
  for the Ghidra output). Measure a pass with
  `GH_DIR=... GCC_FLAGSETS=-O2 GCC_BEST=b.json GCC_MISS=m.txt python3 tools/gccmatch.py OUT tools/pipeline/ghall2.py`.
- Fixes: `float_proto` turned `float *` parameters into `float` (checked "float" before "*"), the cause of most
  compile errors on ghidra_out3; Ghidra's int3/uint3/undefined5-7 types; pointer casts in `case` labels;
  arrays that Ghidra split into scalars when their address is passed (`local_a0[16]` became sixteen
  locals) are merged back, and partial arrays (`float local_50 [5]` plus stray elements) are extended. The
  merged draft is an extra candidate next to the plain one.
- Result on the 1842 unmatched game functions (ghidra_out3): compile errors 279 -> 89, 1749 drafts scored
  (was 1563), 87 better and none worse than with the old converter, 4 exact matches (cleaned up by hand).
  Against the old ghidra_out2 drafts: 215 better, 46 worse (Ghidra itself, mostly char -> uchar params).
- Braced vs unbraced single-statement `if` returns compile differently (MATCHING.md).

## Session 43 — hand-matching close Ghidra drafts (28–53 off)

- Matched by hand from the ghidra_out3 drafts: func_088A490C, func_0896AF14, func_0881FCBC, func_0889F4E0,
  func_0895499C, func_0888A8D8, func_088FDB20, func_0881E1C0, TriggerGet_LoadAssets; the permuter matched
  IfModel_LoadAssets2 (a pointer to the position array taken early; renamed, re-verified).
- Switch tables: the case bodies follow the order of the cases in the source. Map the jump table to the body
  labels (case value -> body address) and write the cases in body order (func_0896AF14 ordered by return
  value, func_0889F4E0 in reverse). Both matched on the first try after that.
- Ghidra drops arguments that are only visible in a call's delay slot (func_08943BA4(o), func_0881E6C4(o->f0),
  func_0888B388(o->f4AC)); a 1-off `move $a0, ...` vs `nop` is usually that.
- Placement new for allocators other than Mem_New (MATCHING.md).
- func_0895BFAC keeps `&f->f78->s` (the sub-object at +0x50, as in func_0895BE1C), not the object.
- Near misses: func_0895BFAC (3 off, float store scheduling around `f188 = a`), func_088108B4 (15, branch
  layout of the `g_GameState.flags & 8` tail), ScriptOp_VarMath (53, if-chain on k < 6), func_089593AC (36).
  The first is in permuter bundle jobs12 with the other two; func_088108B4 failed there on its
  `#include "game/save.h"` and needs inline declarations before it can be re-queued.
- Permuter (jobs12) matched func_089593AC with junk (an empty `if` reading bg->f1A4 twice); the clean
  version only needs the `||` branch first, bg re-fetched in the else branch, and a copy `int id = k;`
  used for the second check and func_0896AAFC (register allocation). Junk output in perm6/rejected.
- Permuter runs 9-12 otherwise without matches; closest: Script_LoadFile and func_08912388 (score 5),
  func_08918CF4 (10), func_088E49F4 (20).

## Session 44 — asmfacts.py, Ghidra drafts with C++ shapes

- tools/pipeline/asmfacts.py (MATCHING.md): real signature, per-call argument registers, prototypes, field
  types, globals as struct bases, jump-table order, C++ hints; `--check drafts.json NAME...` lists where a
  Ghidra draft disagrees. Trust its signature warning: func_088D4C14/func_088D574C took 1 parameter, the
  draft's two extra arguments were registers the callee never got (not saved across the first call).
- With the checker, batches of 6-8 drafts matched 4-6 each on the first or second compile.
- C++ shapes that Ghidra hides (all now in MATCHING.md): `new T(args)` (Mem_New + null check + ctor call,
  func_088D6D7C/func_08913D44/func_088D9988), a local object whose ctor/dtor are called with `(&s)`/`(&s, 2)`
  (func_08918CF4), a 0x40-byte struct passed by value (func_088635E8), a VFPU vector with x/y/z copy ctor and
  `__attribute__((aligned(16)))` (func_088635E8, func_088F8D08, func_0895DD6C), a handle assigned from a
  temporary (`o->f88[i] = H(-1)`, func_088D9988), the vptr after the class's own members (func_088863E4),
  C++ `bool` (`sltu; andi 0xFF`, func_08866618).
- Values copied through a 16-byte temp at sp+0x10/sp+0 with interleaved loads/stores are a vector built from
  a `const V3 &` (func_0895DD6C); a lerp written `lo + (hi - lo) * t` loads lo first (func_08944F14).
- Near misses: func_0895F890 (20, bool/char store) func_088D82AC (6, regs) func_088B607C (2, sched) func_0890B3C0 (10 params) func_088DC7EC (25 regs) func_0884B8FC (28) func_088C503C (29) func_08826DDC (25, C++ clamp) MsgDialog_Start (frame 2x params) ScriptOp_Money (6, sched) func_0884BB68 (39) func_0893B238 (50, vec2 temps); func_088FBA24 (49, regs) func_08916A38 (params spilled to stack, no s-regs) func_0896D524 (42, const order in V temps); func_08815FFC (49, regs) func_0882AD94 (26, rand value spilled to sp+0) func_0887C224 (29, locals layout a@8 b@0x20) func_0889F8CC (52, 1..3 state dispatch layout) func_088B176C (90, s-reg order; widget color noalpha) func_08866EA0 (C++ list push_back of a by-value struct); func_088C07A0 (12, s-reg swap) func_088E3F24 (51, utf8 table walk) func_088F04B8 (42, handle lookup gotos) func_088BA8B8 (41, fade regs) func_088BAAC4 (C++ bool pad checks g_Pad.btn[5/3].pressed).
- Later in the session: the func_0888A8D8 state-machine family (func_0888A588/A704/AA44/ABE0) from the
  template, with `p = o->f4C8; p.a = k;` (whole-struct copy, then overwrite) and `== 1` result tests;
  func_08863500 and TriggerUse_LoadAssets from today's templates; func_08833470 with a C++ RNG object
  (MATCHING.md); func_088D82AC from a junk permuter result (clean form keeps `int one = 1`).
- More near misses: FieldObj_ToggleRaniDoor/JinakoDoor and func_088DC7EC (list pointer and index want
  s4/s5, every form gives s6/s7 as in the matched ToggleShield* siblings); func_0882AD94 (22 off with the RNG
  object, the target stores only the stepped state); func_08813554 (55, keeps o in s0); func_089123AC (19);
  func_0893BCC4 (38, s0/s1 swap).
- Speed-ups (all in MATCHING.md): tools/families.py (docs/FAMILIES.md, 111 families of unmatched look-alikes,
  279 functions); stop rule for s-register-only diffs; `asmfacts.py --protos` fed into Ghidra (ghidra_in4 ->
  ghidra_out4, 6765 prototypes applied): 440 drafts better, 233 worse (keep the better per function), 5 exact
  matches (func_08867108, func_0891205C, func_089559D8, func_088F8E50, func_088F91A8, cleaned up);
  tools/pipeline/variants.py (readable variant hill-climb) matched func_0895BFAC and re-found the
  func_0888A588/func_08967978 fixes in seconds; on raw Ghidra drafts it only nudges scores (13 of 91 closer).
- Family 1 (26 functions, func_0886BF7C first) is an STL-style `list<T>` erase loop (EDG): size() through
  `distance()` with an empty input_iterator_tag at sp+0x38, iterators in stack slots, `delete` with a null
  check (Node has a destructor). The loop body matches with the List template from func_08868540 plus
  begin/erase/++/!=; the size() copy chain (begin/end temps 0x28/0x30, params 0x20/0x24, first 0x3C) does not
  yet. Next: SGI-STL shapes for distance (by-value params, iterator_category) and the list's size().
- include/game/stl.h (STLport-shaped List, studied from the ProDG installer's STLport headers as reference only):
  all 28 list-erase family functions plus func_0890F374, func_0884294C. Near misses: func_0886325C (iterator
  and it++ temp slots swapped), func_088633A8 (46). About 15 more functions use the size() pattern.
- fromtemplate --relayout works but barely helps: remaining look-alike misses are scheduling, not layout.
- Ghidra pass 5 (asmfacts --structs, ApplyStructs.java, ghidra_in5 -> ghidra_out5): struct-typed drafts are
  more readable; vs the best of out3/out4: 127 better, 390 worse; 2 exact matches (SaveData_InitExtraParams,
  func_08954330, still in Ghidra style). Keep the best draft per function (scratchpad gbestm/gbest5).
- m2c vs Ghidra (m2c from GitHub in ~/m2c, outside the repo; generator: n32 register names back to o32, plain
  `.L` labels, m2cfix2): 1396 m2c drafts, ~530 compile. Where both compile: m2c closer for 278, Ghidra for
  196, 48 equal. Within 5 instructions: Ghidra 9, m2c 14, best of both 20; within 10: 19/24/37; within 20:
  95/64/124; within 30: 209/127/245. m2c wins the close plain-C ones, Ghidra covers far more (types, C++,
  big functions). Use the best of both per function (scratchpad gbest_all.json). 1 exact match
  (func_088F9B9C, cleaned up).
- m2c with a context (asmfacts prototypes + the 1072 parameter structs, scratchpad m2cctx.py; PSP passes args
  5-8 in registers, so m2c's "missing stack arg" markers are replaced by 0): 459 drafts compile (plain: 529),
  126 better than plain m2c, 69 worse. Best of Ghidra+m2c+m2c-context: 26 drafts within 5, 45 within 10,
  141 within 20, 259 within 30 (scratchpad gbest_all.json). 6 exact matches; MainMenu_LoadAssets,
  func_088FBD38, func_08941524 rewritten cleanly; func_088CA794, func_08914598, func_089565E8 match only in
  m2c's form (scratchpad goutm2/) and still need a clean version.
- No STLport vector/map/string fingerprints; the game's STL use is list only. stl.h has insert/push_back;
  func_08867A38 (push_back of a 0x2C struct) is 1 off (`or v0, a1, a3` operand order).
- Mid-size (256-1023 B) pass from the merged drafts: func_08806640, func_088FEE00, func_0884151C,
  func_0887CC88, func_088C9FF4, func_088F0A64, Game_Frame, func_08887584, plus func_089124B0 from the
  small-function sweep (514 small drafts climbed in the background: 1 match). Typical draft fixes: m2c's
  scaled pointer offsets (`&g + 0x910` on an int pointer: use a char pointer), stores m2c placed after a
  call, float arguments Ghidra/m2c dropped (func_088F85C0 takes a trailing float), a comparison result that
  is really a fourth argument (func_089124B0).
- Near misses (register/scheduling only, stop rule): func_088B6190 (2), func_0895AA60 (3). func_089677BC,
  func_088C14F8, func_088E2A00, func_088CFB8C and func_0894900C are matched (see below).
- tools/patterns.py (docs/PATTERNS.md): instruction runs shared by many functions. Biggest real helpers: a
  flag-bitset test `Flag_Split(id, &word, &bit); (w[word] & (1 << bit)) != 0` as C++ bool over 7 three-word
  bitsets (14 battle functions, 0x0883xxxx-0x0886xxxx; func_088636B4 is 29 off on s-register order only with
  `struct Bits { unsigned w[3]; bool test(int id); }`), a layout part-position computation (9 UI functions,
  the func_088CE5C8 family), the name-entry character copy (7 functions, matched siblings NameEntry_Move*).
  The top two runs are plain 16-word struct copies.
- Struct-typed drafts + draftfix + variants + draftclean: func_088C1C90 (state machine with fall-through),
  func_0893A9B0, InfoMatrix_Init, func_0889E860, func_088E4630, func_0894900C. Near misses: func_0888D920
  (needs func_088B67B0(..., 1, 1) but then the 1 is kept in a saved register), func_08804A78, func_08837ED8.
- Clean rewrites of the 0x088C0000+ near misses from the asm (not from the drafts): func_089677BC (int arrays
  of 4 written in one loop), func_088E2A00 (Rect structs on the stack), func_088CFB8C (func_088DE84C takes no
  argument), func_088C14F8 (CPP: the pad test is an inline bool helper, which gives `sltiu` + `andi 0xFF`;
  a deep `+ 0x14A0` must be a struct field or SNC emits a separate addiu). func_0895AA60 stays 3 off: the
  count lives in t0 and is moved to v0 at the return; declaration order, loop forms, types and C++ do not
  change it (permuter job). variants.py drops text before the first //== section: put types inside it.
- Fresh scoring of Ghidra passes 3-5 for the 742 unmatched functions under 1 KB at 0x088C0000+ (C and CPP):
  best per function within 5: 3, within 10: 7, within 20: 41, within 30: 100. Clean rewrites matched
  func_088CBED8 (CPP; func_088CBBB0 takes the panel: an a0 left untouched before a call is an argument),
  func_0893B830 (field-by-field rect copy, then the two floats in locals before the call, so they load
  before the int arguments), func_0894D6F0 (n * sizeof(Mtx) computed once and reused for the return).
  Near misses: func_088CE5C8 (7, s7/fp swap; family 4 template: aligned(16) Vec2, color union passed as
  rgba, `int *sel = &m->sel` hoisted, name local), func_08914454 (7, range check `if (i < 0) ok = 0; else
  { ok = 0; if (i < 4) ok = 1; }`: target copies i to a0 first), func_08947948 (8, scheduling),
  Script_LoadFile (the target loads base twice; only the raw Ghidra int-pointer form gets 4 off),
  func_088FB4B8/func_08912388/func_089153CC (result or argument in an odd register: holder pattern).
- Same pass: func_0895E5B8 (strstr chain, unsigned char result via an int local), func_089066C0 (triangle
  loop `for (i = 0; i + 2 < n; i++, v++)` with unsigned n). Near misses: func_08916C00 (6: the result is built
  in a0 and moved to v0 at the end, like func_0895AA60; best is `if (d < -2k) { r = 4; if (4k < d) r = 2; }
  else if (4k < d) r = 2; else r = 1;` with early cases as `r = 1` in an if/else chain, not returns).
  An enum, short or long return type does not move the result out of v0.
- func_08948EB8 (16-byte Vec at sp+0 before a Mtx at sp+0x10: the frame size gives the vector size away).
  Near misses: func_089078BC (2, the parts load and `i = 0` scheduled the other way round; tried
  declaration, loop and local orders), Dialog_GetError (15, the target loads D_08A29B10 into v0 and moves it
  to a0; a local, an inline getter and a shared local do not change it), func_0890B774 and func_08912FB4
  (holder pattern: the pointer is stored to the stack slot again after the first call; one holder, two
  holders and an iterator struct do not reproduce it). bt.py does not wrap a section in extern "C" when it
  contains `template`: declare the function and its callees extern "C" yourself.
- func_08916D8C (CPP holder pattern): `void *buf = s->buf; if (buf) { R<Sync> h(s); func_08918B5C(buf);
  Heap_FreeOrFail(Heap_Get(3), h.p->buf); s = h.p; s->buf = 0; } sceKernelDeleteEventFlag(s->flag); return r;`
  with `int r = 0` (the original keeps the 0 in s0 across the calls). Load-once locals plus `s = h.p`
  after the calls were the missing pieces. Near misses from the same batch: func_0894D620 (9, holder
  R<Pool> on a global, a2/a3 swapped), func_0895FA50 (19), func_0895AB08 (18, nth match of the
  func_0895AA60 slot table), func_0893A660 (25, returns the free slot index; Ghidra drops the return).
- Look-alike templates (similar.py + fromtemplate.py --relayout, then sdiff) are the best source today: 21
  matches in my range from SIMILAR.md at >= 0.8. fromtemplate mangles constants sometimes (NULL -> 256,
  +0x1F -> -0x20, o(0) -> o(1), a dropped `| 0x10`): read the sdiff, not the score. Patterns found:
  search loops over item tables load the base pointer before the count test and start from it
  (`Item *items = l->items; int i = 0; if (i < l->count) { Item *p = items; do { ... ++i; ++p; } while
  (i < l->count); }`: func_088FCFF4, func_088FD0A0); a bitfield compared as a value must be read into an
  int inside the guarded block (`if (ok) { int h = e->hide; if (h == 0) ... }`, func_08955A8C/B48); ori
  zero arguments come from an `int z = 0` local passed twice (Install_OpenSavedDns).
- Open idiom (3 functions: func_0891052C, func_088C8204, func_088C829C): a clamp to [0, hi] where `x < 0`
  is computed with slti/bnez (not bltz) and hi is held in a register (`ori a1, 7; slt a1, a1, x; bnel`).
  func_088C8204/829C also put their 9-int table at sp+0xC in a 0x30 frame (ours at sp+0). Plain locals,
  inline Clamp() helpers and macros all miss.
- Afternoon pass (my range, by family instead of by draft score): asset loaders (Poem, Hunting2, MyRoom2,
  DungeonSelect, Beginning, func_088CB6D4, DungeonHud_Open), the directory-list loaders func_0895E2E8/E200/
  E11C/E418/func_08960A70, dialogs (MsgDialog_Start, SaveDialog_Start), Field_RequestLevelPak,
  Event_FormatPakName, LayoutRes_Get, Sound_PlaySeIndex, Script_UpdateSub and the script ops 05/0C/0D/0E/1B/
  1C/Vars/Money. Recurring idioms:
  * `{ int r = 1; x->flag = r; return r; }` when the target sets v0 = 1 and stores v0 (MsgDialog_Start,
    SaveDialog_Start, Field_RequestLevelPak); `on = 1` placed where the target first materialises the 1 in
    an s-register (Poem_LoadAssets).
  * `move a0, a1` at entry = a local copy of the parameter used for the tests (`int k = kind;`,
    Event_FormatPakName); a pointer parameter copied to a second s-register likewise (Install_GetStatus
    gets to 17 with `Install *p = install;`).
  * A field reloaded right after it was read or stored = the same field read through another type
    (anonymous `union { int *pc; char *str; }` in ScriptOp_Collision); load several operands into locals before
    a run of global stores (ScriptOp_GameFlow); `p = s->data = f()` when the store comes before the copy.
  * Stack frame bigger than the locals: a struct by value (MsgDialog_Start takes a 0x29C-byte Params by
    value: the caller-side copy explains the unused 0x29C bytes at sp+0), a 4-byte field after an array
    (func_0895E2E8's Dir is 0x380C), 16-aligned vectors.
  * Block-local `int j` in a second switch case when the target swaps the -1 constant and the result
    between s-registers (Hunting_LoadAssets2).
  Open: ScriptOp_Pad (63: single-compare bools keep an andi 0xFF), Script_Update (60, s0/s1 swap only),
  Model_ShowShape (23, s-register rotation), Field_RequestResidentPak (12, a0/a1 swap), Sound_LoadBank
  (18), Hunting_LoadAssets (22, temp registers; needs `float *pp = position` to keep the dead stores),
  func_088DC7EC/func_088DC8BC/FieldObj_Toggle*Door (register numbering in list walks).
- Finding work by shared callees (unmatched function whose jal set equals or overlaps a matched one) beats the
  instruction-shape look-alikes once those are used up: the render command builders (func_088E7A68,
  func_088E77E0, func_088E8110, func_088E8244, func_088E8388, func_088E848C, func_088E790C, func_088E859C,
  func_088E86F8: allocate func_088E73C4(size), func_088E7448(cmd, layer, pri), fill, return 1), the screen
  part placers (func_088CCF70, func_088CBDF8), func_088D8380/func_088D8024 (pak-name builders),
  func_088FDC44, func_08944B14, func_08946540, func_088F5D04 (file fix-ups with the Hp holder),
  func_0893B920 + DialogBox_DrawFullScreenArrow (Text_Parse users), func_088D8B50/func_088D8C04,
  func_088CE4F0, func_088EEB70, func_08925288, func_088E2708.
  Idioms: `x = a < 0 ? 0 : (a > max ? max : a)` is the clamp when the max is compared with slti (immediate);
  a clamp-by-pointer inline (`*v = *v < lo ? lo : (*v < hi + 1 ? *v : hi)`) keeps both stores of a field
  (func_088E7A68); `if (cmd) { ...; return 1; } return 0;` puts the null return at the end; the RHS of
  `o->f = *(V3 *)(call() + 8)` must be evaluated into a pointer local when the target computes &o->f after
  the call (func_08946540); `(float)(int)` conversions inline in each expression rather than shared ints;
  a call result used for a compound assignment goes through a local pointer (func_088D8B50).
  Open: func_088DAF9C (s-registers), func_088CCD5C (23, s2/s4), func_088DD514 (72), func_089194FC (42),
  ScriptOp_Compare (120: pc must land in v0), func_08911218 (0x2C-stride channels with fields past 0x2C).
- Evening pass (2026-12-10): collected 35 Codex matches (menu loaders, List<T> insertions, mesh routines);
  fixed the parallel C++ verify failures (each SNC compile now runs in its own worker folder, so `c0.ti`
  is no longer shared). Look-alikes at 0.7-0.8 from fromtemplate were all misses (0 of 31). Shared-callee
  search (unmatched function whose callee set overlaps a matched one by >= 60%) gave func_088D6440,
  func_088D6548 (pak releases over two 15-entry name tables, first try), func_088E104C (constructor with a
  doubled store), Field_RequestResidentPak (declaration order), func_088DBCBC (FieldObj flag toggle).
  Open: func_088DC7EC, func_088DC8BC, func_088DC93C, func_088DC9E8, func_088DCA94, func_088DCBA0
  (FieldObj list walks: the list pointer and index want the low s-registers, every form gives them the
  high ones; func_088DCBA0 needs the by-value V, 26 off), func_088DB4C8 (6, temp registers),
  Sound_StopNote (16, s2/s3 swap), func_0890D438 (43, holder spills: right slots, wrong store order),
  func_0893FDE0 (28, holders stored twice, once per call group), func_088EE8A8 (1: `add.s f22, f20, f22`
  wants step + angle), Sound_FreeBank (43, holder of `o + 4*i` with the
  bank at +0xA4; the target re-materialises -1 after the call).
  Permuter (~/ccc/jobs7, 20 min each, run with /usr/bin/python3) found nothing usable for func_088EE8A8,
  func_088DB4C8 or Sound_StopNote: the better scores all changed behaviour.
- ScriptOp_Chara (24008 bytes, 185-case switch) is in progress outside the repo in
  /mnt/d/CCC/claude-wip/chara (README there): all cases written, exact alignment 92.2% (loose 96.8%).
  Findings: the name skip must be a statement macro measuring through the `s->str` alias (an inline function
  hits SNC's per-function inline budget and is called out of line; V3 copy constructors likewise, so copies
  are written field by field); case 17's actor is a function-scope `Actor *cur = 0` that cases 124/125/158
  read without setting; saved-register choice is priority-ordered, so a few missing `s->pc` reloads moved the
  script pointer from s4 to s5 across the whole function.

## Script ops round (2026-12-18)
Matched: ScriptOp_Pad, Compare, Pak, 25, 22, 23, RenderAnim, Memory, MobCtrl, 0F, 21, ExtData, RenderTask,
Control. Near misses parked outside the repo (claude-wip/scriptops, README there): Flow, Sound (96.9%),
Battle (98.3%), Event (99.5% modulo s1/s2) - all register-allocation leftovers, permuter jobs. Next:
ScriptOp_Save (drafting), then Motion, Field, Params, FieldScene, 1E, Proc, Game, 14, FieldObj, 19,
then back to ScriptOp_Chara (92.2%, claude-wip/chara).

## Script ops, second round (2026-12-18/19)
Matched: ScriptOp_Motion, ScriptOp_Battle, ScriptOp_Field (plus the 14 from the first round).
Drafts outside the repo in /mnt/d/CCC/claude-wip/scriptops (README.txt lists what is left in each; best
drafts are named ScriptOp_X.best*.txt, permuter runs in perm/ via claude-wip/snperm_tag.py):
Save 99.2%, FieldScene 99.0%, Game 98.8%, Params 94.8%, Proc 87.5% (93.8% ignoring registers),
ScriptOp_BattleUnit 77.6% (one register choice), Event/Sound/Flow from round one. The tails are register
allocation or scheduling; permuter jobs. ScriptOp_Effect, FieldObj, 19 are being drafted, then ScriptOp_Chara.

## Script ops, third round (2026-12-19)
- Matched ScriptOp_Save, ScriptOp_Params, ScriptOp_Flow, ScriptOp_Effect (patterns in docs/MATCHING.md:
  dead early assignment for register order, unused `&t` to keep a struct in memory, early-return inline
  bool helpers, `else x = 0.0f`, switch compare-chain order, pc-in-v0 without a pc local, `default:` last,
  inline helper locals at the frame end, bool setters keeping `and ~bit`).
- Near misses (drafts outside the repo): FieldScene 99.7% (case 91), Game 99.5% (cases 10, 80),
  Proc 98.9% (96, 104, 106), Sound 96.9% (case 0), Event 88% (s1/s2 swap only), ScriptOp_BattleUnit 77.6%.
  Not started: ScriptOp_FieldObj, ScriptOp_ActorAi.


## Shop, gallery, battle and surface pass below 0x088C0000 (2026-12-22)
Matched: func_0884E00C and func_088A46D8 (`-O3 CPP`), func_088A8080, func_088A81CC, func_088A832C and
func_088B9680 (`-O2 CPP`). New shared header game/shop_request.h (used by func_088A8080 and func_088A81CC).
- func_088A8080 / func_088A81CC (item and equipment purchase or sale total): initialising total, balance and
  message to zero before the branches fixed the last 15 register and scheduling differences.
- func_088A832C (money display): reading the money into a local after the colour lookup fixed 16 differences.
- func_088A46D8 (gallery group list): only the change from -O2 to -O3 was needed, 57 differences to 0.
- func_0884E00C (battle mask from six rolls): -O3 fixed the last 13. Slot 0 uses a roll but never sets a bit.
- func_088B9680 (tinted Surface rectangle): inline bool flag checks; the vertices start at sp+8, modelled as
  eight bytes of leading padding whose purpose is unknown.
Near misses (drafts outside the repo, instructions off):
- IfModel_LoadAssets 2: mode pointer in a1 instead of a2 at +0x148/+0x14C. One stack struct with path,
  position and model keeps the model reloads without volatile. Setters, C++, XC and O3 did not help.
- func_0884F8E4 2: move and spill reversed at +0x3C/+0x44, also with O3.
- func_08843B68 2: green mask and blend factor transfer reversed at +0x48/+0x4C, a scheduler priority tie.
- func_088443F0 7: position copy before Vfpu_Vec3Sub. Reversed chained zero initialisation fixes the first stores.
- func_0889ED80 19: table iteration registers, one instruction long.
- func_0886CC24 19: the mask is read and written inside the four-slot loop; caching it merges two loads.
- func_0882A994 24: SNC turns the indexed endpoint into a second walking pointer, two extra instructions.
- func_08841760 28, func_088B12F4 35, func_0886CF18 49, func_0888F088 51, func_088331D0 68.

## Pass over 0x088C0000 and up (2026-12-22)
The last run matched 21 functions, all `-O2`: func_088DA618, func_088DAA68, func_088DF6C4, func_088E0800,
func_088E5E60, func_088F42D4, func_088F4914, func_088F6320, func_088F6830, func_088F9320, func_088C939C,
func_089033C8, func_08909E30, func_0890F790, func_08941E10, func_08942560, func_089429D4, func_08942D8C,
func_08943198, func_0894A588, func_0894C218. The new patterns are at the end of the pattern list in
docs/MATCHING.md.

Retry of the functions under 128 bytes (skipping VFPU and CRT): func_08915154, func_08912FB4, func_0895AA60 and
func_08953B00 matched, all `-O2 CPP`. The first two keep values on the stack where a plain draft uses
saved registers, so that group is not a dead end: see "Parameters spilled to the stack" in docs/MATCHING.md. The same
recipe then matched func_0895576C, func_089172BC, func_08910F84 and func_088FDE60 (`-O2 CPP`).

Open functions from that group. The original looks like it saves registers around each call, which a holder only
partly reproduces:
- func_088E1A24 4 (func_088E1AAC has the same code), func_08947D80 18, func_0890D438 19: `move a0, v0` belongs before the reload from
  the stack, ours loads first. `delete` with a class operator delete uses saved registers instead.
- func_08943914 4: only the order of the five stores at the start.
- func_08943878 5: registers only, with the pool read through a constant address in the test.
- func_08918290 9, Sound_FreeBank 8, func_088F0904 34.
- func_088C0590 10, func_08912E54 54: a hoisted constant is loaded again after the call and the hoisted copy is dead.
Sweep of 110 `-X` variables with values 0 to 3 on eight natural drafts from this group: 178 of the 440 settings do
not compile, and none of the others matches any of the eight.

`%hi` loaded again after a branch where ours keeps it in s0: func_089564D0, func_08956594, func_0895644C,
func_08956524, func_088C0FA4. Still unsolved. Pragma control variables 0 to 5, the `-X` options, early returns,
loops, switches, inline helpers and destructors were tested on some of them and none reproduces it. For func_089564D0, reading the test
through a constant address (`*(int *)0x08AF0CE0`) and the body through the symbol gives the right shape with 3
register differences.

Near misses (drafts outside the repo, instructions off after aligning both listings):
- func_0893F334, func_0894EF4C, func_088F4E08, func_08962110: 2 each.
- func_088FB4B8 2: a nop in the delay slot and `sw a1`, ours copies a1 to a0 first.
- func_08912388 2: ours swaps the two arguments through a2, two instructions longer.
- Dialog_GetError 6: D_08A29B10 is loaded into v0 and moved to a0, ours loads a0 directly.
- func_089555BC 7, func_0894D680 10: the index is stored through a copy of the pool pointer made in the delay slot.
- func_0895FC54 5, func_088E2170 6, func_088F0E1C 6, func_089A56C4 7.
- func_088F1120 8: in switch cases 0 and 1 the data pointer belongs in a1 and the count in a0, ours are swapped.
  One merged body for both cases gives the right registers but the wrong block order. About 500 forms tried.
- func_08964070 8, Atrac_Decode 8, func_08958E48 8, func_089A6290 10.
- func_088C3678 36: f14 and f15 swapped in two sprites, and the setup before the digit loop.

tools/sdiff.py has no `O3` flag: it compiles with -O2 without a warning. Use tools/bt.py for `-O3` tests.

func_089078BC matched with `-O2 CPP` and a volatile count. It also matches without it under `-O2 -Xsched=1 -Xdefvol
-Xalias=0`, like its six neighbours from 0x0890776C; see the end of the pattern list in docs/MATCHING.md.

Partner batch on base f9c3cb02: func_0880843C (`-O2`) and func_0884E400 (`-O2 CPP`) matched. Near misses from the same
batch (drafts outside the repo): func_0889E138 8, func_0880F504 16, func_0889ED80 18, func_08858F8C 20,
func_08859198 26, func_0884F3B0 27, func_0889DD4C 96, func_08855DD8 127, func_0884D960 145.

Game functions with inline VFPU code: 22 matched, 17 of them from the partner. They live in `src/vfpu/`, the only place
where inline assembly is allowed, and each file carries its own copy of the matrix helpers so that no assembly ends up in
`include/`. Save such matches with `SAVE_DIR=src/vfpu python3 tools/collect.py DIR`. tools/guard.py looks for `asm (` and
does not see SNC's `_asm { }` blocks, so check by hand that these stay in `src/vfpu/`.

Two startup functions also live in `src/vfpu/`, because each has one instruction that C cannot express: Crt_UserMain
(`sw rX,4(k0)`, newlib's `_REENT_INIT_PTR` as a macro, everything else plain C) and func_0896DB1C (`break`). The functions
they call through address 0 are weak symbols without a definition; their `user_*` names are descriptive.
- SNC reuses one address register when loads, multiply and stores are separate `_asm { }` blocks. Without the split the
  address is computed again.
- `vmmul.q E000, E200, E100` and `vmmul.q M000, M200, M100` are two different helpers; take the form from the target.
- Quaternion to matrix is written with swizzles (`vmov.q C100, C130[w,z,-y,-x]`); SNC emits the prefix instructions.
- func_08907A00, func_08907E80 and func_089084E8 need `-O2 CPP -Xsched=1 -Xdefvol -Xalias=0`; run tools/gccmatch.py with
  `GCC_FLAGSETS` set to that. `TruncateToInt` keeps a repeated truncation that the compiler would merge, and
  func_08907A00 has an empty asm statement before its last call. Both reproduce the bytes and are probably not what the
  original source had.
- func_089084E8 reads the scale key times through the positions pointer, as the original does.

The last 16 functions of the vector library (0x0899889C to 0x08999DC8) are matched with the GCC 3.3.3 PSP build from
tools/gcc33, so no function with VFPU code is left. `sceVfpuQuaternionFromMatrix` is plain C, the others are inline
assembly inside C.
- They were assembled with SNC's `pspas.exe --undef-as-extern` in place of Sony's psp-as. That setup reproduces 218 of
  the 232 older gcc33 files, all of `src/vfpu/` included. The misses that were looked at come from delay-slot filling and
  the nops after `mult`.
  `tools/lmrun.py` does this by itself when psp-as does not know an instruction (`vsync2` in `sceVfpuMemcpy` and `sceVfpuMemset`).
- `register void *r __asm__("$2") = a0;` gives the early `addu v0, a0, zero` of the RotX/Y/Z functions and Hermite.
- `sceVfpuQuaternionFromMatrix` needs `-frename-registers -fno-math-errno` with `__builtin_sqrtf`; `sceVfpuMatrix4Rot`
  needs `-frename-registers` and three inlined single-axis helpers.
- `sceVfpuMemcpy` needs `-frename-registers -fno-gcse`. `-frename-registers` takes the register that was unused the
  longest, so an empty asm statement that reads the base address again in two places keeps $9 out of its reach, and the
  constant 4 is loaded into $2 by an asm statement. This reproduces the bytes and is probably not what the original
  source had; it was most likely a `switch` on `src & 15`.

Batch of eight functions of 968 to 1264 bytes above 0x088C0000: Pad_Update, Backlog_Draw, func_088EC3C8, func_088FA5F8,
func_0893BE80 and func_089A5238 matched with `-O2 CPP`. Two are near misses with the right shape:
- func_0893FFE8 (60, 11 of them not only registers, one instruction short): copying the matrix argument to a local inside
  the first `if` fixes s1/s2 but moves the position reads; `count < 2` is computed in both branches before the segment
  copy in the original; a0/a1 are swapped in the loop that finds the last active segment. The parameter order
  `(Trail *, float *, float, float)` gives the same code as with the matrix last.
- func_08953610 (106, 9 of them not only registers, same length): the chunk pointer is s0 and the header s1 in the
  original, and the chunk type, data pointer and object share s3. Ours has them the other way round, with an extra copy
  of the chunk pointer after it advances in case 2.

## Note for the agent working above 0x088C0000 (2026-12-23)

- `func_0894C218` was corrected: `func_089497C0` belongs to kind 7, not kind 6. The code was identical, only entries 4 and 5
  of the jump table at 0x08A1F938 were swapped, and nothing compared the table. Pull before you touch that file.
- Two gaps in the verifier are closed, so a match can now fail where it used to pass:
  - `tools/gccmatch.py` resolves the helpers the compiler calls by itself (`__muldf3`, `__divdf3`, `__adddf3`, `__subdf3`,
    `__floatsidf`). func_088092C8 had passed with a multiply where the game divides.
  - `tools/lmrun.py` (`data_diffs`) compares jump tables, constants and strings in the object with `build/fate_main.bin`. It
    prints `MISS NAME: table ADDR entry N` or `data ADDR`. It needs the image, so run `python3 tools/build.py` once first.
- Run `python3 tools/verify_changed.py` before every commit. `tools/build.py` does not compile the C sources, so its OK says
  nothing about a new match. Fix a table miss by moving the case labels, not the bodies: the bodies are already in order.
- The name strings in rodata give three real names in src/libc: func_0898946C is `acosf`, func_089895A4 is `asinf`,
  func_089896DC is `atan2f`. They are not renamed yet.
- 11 functions were renamed because their names change the code of their callers, among them Heap_New (now Heap_NewOrFail) and
  Layout_IsMotionEnd (now Layout_IsMotionStop). After pulling, run `tools/split.sh` once so that asm/ has the new names. Read
  "The name of a called function changes the code" at the end of docs/MATCHING.md: it probably solves near misses above
  0x088C0000 where values are spilled to the stack around a call or a constant is built again after it.
- The 32 list clears from 0x0899EFF8 to 0x0899FEF8 were renamed too (List_ClearNoFail_<address>). Run `tools/split.sh` again.

## Session 45: three fixes to the PSP GCC build (tools/gcc33)

Method: compile the functions that matched only with Sony's own psp-gcc and look at the first scheduling
or if-conversion decision that differs. Their source is known to be right, so every difference is a
difference between the compilers. **Rebuild cc1 (tools/gcc33/build.sh) after pulling this.**

- (Withdrawn on 2026-12-25, see "The high-part multiply" below: it does not cost an extra cycle.)
- A multiply keeps the multiply unit busy for 5 cycles, not 4.
- If-conversion moves blocks of up to 3 instructions above a branch (GCC's limit here was 2). Seen in the
  original as argument or struct copy set-up standing before the null check that guards it.
- A conditional move with a float comparison no longer makes the compiler crash.
- Result: func_0899E3B0, func_08976CD8, func_08976F28, func_08978DFC, func_08986DBC and one libgcc
  function, so far reproduced only by Sony's compiler, now match with this build too. func_0899BD58 and
  `__muldf3` matched with their plain source. No other match changed except func_0897A0C8 (new source).
- Near misses drafted before this fix were tuned against wrong timing: go back to the plainest source first.
- -frename-registers never gives a value the register it had before the pass, so a target register that
  looks skipped tells which register the allocator had chosen.

## Session 46: library near misses solved by facts, not by permuting

**Rebuild cc1 (tools/gcc33/build.sh) after pulling: the patch has a new switch, `-fpsp-no-ins`.**

- `__pack_d`: Sony's libgcc never uses the PSP-only `ins` instruction. With `-fpsp-no-ins` bitfield stores
  go through the generic and/or code and the plain GCC source matches.
- func_0897C868: GCC 3.3 marks a function as pure when its body was compiled earlier in the same file and only
  reads memory. The scheduler then treats a call to it differently (here: the prologue goes before a `char`
  store). When the store and the first call are in the wrong order around the prologue, declare the small getter
  `__attribute__((pure))` or put it in the file.
- func_0897CBD0: a value that sits in an argument register for no visible reason ($t2 = sixth argument) is an
  argument the draft leaves out. Compare the prototype with the other calls through the same pointer.
- func_0898C344 is SNC, not GCC (its neighbours are the libc files). It reads an uninitialised local: SNC uses `$zero`
  for it, which gives `b` over the dead branch and `lw v0, 4(zero)`. Check the compiler of the neighbours first.

## Session 47: the 64-bit divisions, and a second timing fix in the PSP GCC build

**Rebuild cc1 after pulling.** `tools/gcc33/build.sh` does not re-apply a changed patch to an existing `~/g33/gcc`: undo the old
patch there first (`git checkout gcc-3.3.3 -- gcc`, then `git apply` the new one), or start from an empty folder.

- `__divdi3`, `__udivdi3` and `__umoddi3` are GCC 3.3.3's own `libgcc2.c` (`__udivmoddi4`, GPL-2.0-or-later with the libgcc exception).
  libgcc's makefile builds the division functions with `-fexceptions -fnon-call-exceptions`; that keeps a repeated `divu` whose
  result is not used, because it can trap. A dead division in the target means this flag.
- They live in `src/vfpu/` because GCC's source takes the 32x32 to 64 bit product with a `multu` asm macro. Plain C is 5 to 15
  instructions off.
- Two changes to the build: the pass after reload no longer deletes a repeated division when `-fnon-call-exceptions` is on, and a
  division keeps the divide unit busy for 36 cycles, not 3 (read from Sony's own `-fsched-verbose=5 -dS` dump). All other library
  matches stay.
- Sony's shipped compilers cannot make `__umoddi3`: the game's libgcc has `xori v0, v0, 0` before `movn`, which their later version
  drops. Our build keeps it, as long as `-fpsp-simplify` is off.

## Session 48: the sound bank and MIDI headers, and Sony's bit-field builtins

- Sony's compiler has `__builtin_allegrex_ins(value, field, pos, size)`, `__builtin_allegrex_ext(value, pos, size)` and
  `__builtin_allegrex_cache(op, ptr)`. The sound library builds its big-endian ids with `ins`; a bit-field union does not give the
  same register order. The PSP GCC build has the three builtins now too (rebuild cc1 as described in session 47).
- func_0899C328, func_0899C3B8 and func_0899C448 need `-fno-reorder-blocks`. When every instruction of a draft is right and only a
  shared return block sits in the wrong place, try that flag before more source variants.
- func_0899CB28: reading the size into a local before the stores decided the order of the last four stores.
- malloc_extend_top is newlib's, with one SN change: when the second sbrk fails it gives the memory back, restores sbrk_base and
  returns. strround is SN's own.
- `-fsched-spec-load` (PSP GCC build) moves loads above a branch. sceGuCopyImage goes from 29 to 15 misplaced instructions with it,
  so try it on gu functions that load a global before an early return.

## Session 49: labels and delay slots in GCC code

- A repeated `addu v1, v0, zero` right after a branch that already set it, or a delay slot filled from the fall-through instead of
  the branch target, means there is a label at that point in the source. GCC only removes the copy when no label is in between.
  `goto` to a shared `return r;`, and separate `if (p == 0) goto skip;` tests, gave the last two words of func_08980DCC.
- `if (a || c)` on two plain registers is merged into one test (`slti; sltu; or`). Separate branches need separate `if`s.
- The type of a local's scope matters for registers: `char c` declared in each block, with the loop index shared, gave the right
  saved registers in the same function.
- Sony's GCC has switches of its own; `cc1 --help` lists them. `-mmadd` turns on `mult; madd`, which the ADPCM decoder at
  0x0899A948 uses.
- Extra register copies after `seh` or `sll` in the sound library come from small `static inline` helpers that take or return
  `short`.
- **Rebuild cc1 after pulling** (see session 47: undo the old patch first). `__builtin_allegrex_ins` in the PSP GCC build now works
  like Sony's: one insn that prints `move; ins`, with a read-write output and a scratch register, so the base value always gets its
  own copy and the renamer leaves the result alone. That was the one missing `addu a0, s0, zero` in sceGuStart. No other file
  changed.
- To find such a difference, compile a few small test functions with Sony's compiler and with our build and compare the output and
  the `-da` dumps; `unspec` insns and their clobbers are visible there.
- sceGuCopyImage: reading `D_08AF2C84.ctx` into a local before the first test, and giving the buffers their real type (`void *`),
  fixed 50 of 58 words. The pointer-to-int conversion makes one more pseudo register, which changes the order of the whole
  schedule. Write library functions with the real prototypes first.
- sceGuBoneMatrix is Sony's hand-written `lwr` upload, like guSetMatrix_internal, so tools/guard.py allows inline asm in that one
  file too. The first two command words belong to the asm block: only the operand order matrix, offset, 0xFF000000 gives the
  original registers.

### GCC 3.3 register order in libgu/libss (2026-12-24)
- Register numbers after `-frename-registers` follow from the instruction order before the second
  scheduling pass: inside a block the value that dies last is renamed first, and each one takes the
  register that was used longest ago and is free over its whole life. A swapped pair therefore shows the
  original order of the two values. `cc1 -da` writes that order to the `.rnreg` file.
- The first scheduler picks the instruction that kills a register before others of equal weight. In
  `_sceGuResetGlobalVariables` two loop pointers come from the same base, and the one set up last in the
  source is scheduled first.
- A store whose type cannot alias a later store (pointer against `int`) loses its priority and sinks to the
  end of the loop. When one store of a run is out of place, check the type of its field.
- Global allocation gives a value a preference for the register of an expression it is the first operand of
  (`set_preference` in global.c). In `sceGupDepthRange` that preference went away once the sum was stored
  back into `z` (`z = z + (float)offset`), which fixed the last float registers. When only a few registers
  differ, enumerate which intermediate values share a variable before trying anything else.
- The rename sequence also gives the order of `case` bodies in the source, even though the final layout is
  the same for several orders: `func_08995ED0` has case 0, then 2/4, then 1/3. Its error codes go through
  one result variable that is set before each test (`result = code; if (...) goto out;`), and the extra
  constant shifts every later register by one.

## Readability pass (2026-12-24)
- Local variable names can change SNC's output. In `Actor_SpawnFootprints`, `if (limit > height)` compiles to `c.lt.s`/`bc1fl` and
  the same line with the variable called `offset` gives the original `c.le.s`/`bc1tl`. When a pure rename breaks a match, try other
  names before undoing it.
- An extra argument in a call can come from a stale constant in the argument register: `Actor_UpdateScript` seems to pass -1 to
  `Actor_ApplyAction`, which only takes the actor. Check the callee's real signature first.
- `game/vec_ops.h` has the common vector helpers (Copy, Add, Sub, Scale, Normalize, Length and the operators). `T *p = &sum;` in `+=`
  and the `const T *p = &b;` locals are needed; without them about ten files stop matching.
- A trigger zone, a start marker and an area shape's `shape` are all the same `DesignMarker`.
- `Actor_SelectFace` is a second case of the first point: with the parameter called `face` and the loop counter `i` two branches swap their
  operands; `shape` matches.
- `game/actor_flags.h` names the Actor flag bits whose meaning is clear from the code that sets and tests them. Bits still written as
  numbers (in `options` above all) are not understood well enough yet; add a name there once a use proves it.

## Names of the maths, GU and libc helpers (2026-12-24)
- 66 library functions that game code calls got names from their own code: the VFPU instructions (`vdot`, `vcrsp`, `vsin`), the GE command
  numbers, or the newlib source. The project's own VFPU helpers are `Vfpu_<type><operation>`; `Vfpu_Sinf` is the VFPU sine and `sinf` the
  newlib one, and the game uses both.
- `sceGuDisable` was on the wrong function: 089969F8 takes (state, status) and is `sceGuSetStatus`; `sceGuDisable` is 0899699C.

## func_089831A4: one wrong pseudo spreads through reload (2026-12-24)
- The draft was 15 words off in four places that looked unrelated: the return value in the wrong register, a load through `$t3`
  instead of `$a0`, two swapped argument moves and two swapped stores. All of them had one cause: `big = max(big, res.f4)` belongs
  after the `if/else`, not at the end of both branches. GCC's cross jumping merges the two copies, so the code looks the same, but
  the extra pseudo registers change the allocation.
- Reload hands out spill registers in turn, so one more spill register anywhere shifts the later ones, and a shifted register changes
  the dependency counts the second scheduler uses. The `Using reg` lines in the `.greg` dump of `cc1 -da` show the set.
- A target branch that jumps to the middle of the other branch's tail is a hint that this tail is shared code in the source.

## func_089933E4 (2026-12-24)
- `return p ? -1 : 0` plus two `nop`s before the return that no C gives; tools/guard.py allows inline asm in this file for those two
  words only. `-fno-if-conversion` keeps the branch that GCC would turn into `movz`.

## func_0899A948 (ADPCM decoder), and what is left in _sceSsSndp_calcAddPitch (2026-12-24)

- func_0899A948 matches with `-frename-registers -mmadd`. The GCC build in tools/gcc33 now has `-mmadd`: one `madd` and one `msub`
  pattern that only accumulate in LO. **Rebuild cc1 after pulling** (undo the old patch first). Nothing else changed: all other
  gcc33 matches were verified again with the new build.
- psp-as writes `madd` with another CPU's encoding, so tools/lmrun.py encodes `madd` and `msub` itself, as it already does for `lwl`.
- Clamping in place (`x >>= 6; x = MAX(x, ..); x = MIN(x, ..);`) lets `x` keep one register. Nested calls make block-local
  temporaries that take the first register before `x` is allocated, and here that cost a saved register.
- One variable used for two values (`flag` holds the header byte first) is allocated globally instead of locally. That was the last
  difference in the table address.
- _sceSsSndp_calcAddPitch (0x0899AA24) has the right length and order, only registers differ. In the first half the chain that
  ends in the pitch sum gets priority 2250 and the 0x51EB851F chain 2045, so the sum takes s0. Forcing the opposite order in the
  allocator removes about half of the differences. The rest suggests the last argument of the second call is sign-extended later in
  the first scheduling pass than in our source. Types, inline helpers and compiler flags do not change it.

## The two C++ array functions (2026-12-24)

- Both compile with SNC `-O2 -g`; `-O2` and `-O4` and up are further off, and C, C++ and `-Xc=cp` give the same result.
- `__0FRarray_new_general...` (0x089882EC) matches now, see the entry at the end of this file.
- `__0FUarray_delete_general...` (0x089885D8) matches now, see the entry of 2026-12-25 below.

## __do_global_ctors (2026-12-25)

- Matches with SNC `-O2 -g`. The last 8 differences were two swapped registers in the bubble sort's outer loop. The counter has to be
  copied from the entry count first and the bound computed from it in the loop condition:
  `for (remaining = count; last = remaining - 1, remaining = last, remaining >= 0;)`. Computing the bound from the count directly
  gives the bound the count's register.

## _free_r and array_delete_general, and special callee names in the libraries (2026-12-25)

- Both were held up by a placeholder name for a callee, see "The name of a called function changes the code" in docs/MATCHING.md.
  That applies to library code as well. After pulling, run `tools/split.sh` so that asm/ has the new names.
- 0x08991C8C is newlib's `_malloc_trim_r`. With the old placeholder name, `_free_r` was 144 off although its source was right.
- 0x0898824C pushes an array entry on the exception stack. Its callers show that its name has one of the special words, so it is
  `EhStack_PushArrayAlloc` now. The word is certain, the rest is descriptive. `array_delete_general` then needed only the order
  release, array, count, width, dtor, release_fn, sized for the guard fields.
- `_free_r` keeps newlib's variable names: with others, several `addu` operands change places.

## add_separators (2026-12-25)

- Matches with SNC `-O3`; with `-O2` the same source is 10 off.
- A `switch` with the `'.'` case first gives the compare chain with branch-likely jumps ('e', 'E', then '.').
- The state and the dot stay struct members that the loop uses directly. Locals that are copied back, or a pointer to the struct, change
  where the constants are loaded.
- One pointer is used for both loops. With `e--` in the second loop every instruction is right, but the temporaries are numbered
  differently. If only temporaries differ, check whether two loops share a variable.

## gccverify.py counted a missing compiler as a match (2026-12-25)

- `tools/gccverify.py` now counts a function only when lmrun reports `M0` for it. Before, a compiler that could not start gave no output,
  and every file was reported as matching. Results of older runs for gcc131 and gcc171 only count where those compilers are installed.
- With our GCC build all files that name it in symbols/matches.tsv verify (src/cri 201, src/gu 42, src/libs 15, src/libc 5).
- In src/gu and src/libs six files match with Sony's 1.7.1 compiler and not with ours: __pack_f, func_0899C328, func_0899C3B8,
  func_0899C448, func_0899CB28 and func_0899CC20. func_0899CC20 is 74 off with ours.
- func_0899CE68 follows directly after those. With ours the best draft is 47 off with the right length, only temporaries differ, and it
  needs `-fno-strength-reduce`, which no neighbour uses. Test it with Sony's 1.7.1 `-O2 -G0 -frename-registers` before more work on it.
- _sceSsSndp_calcAddPitch is 46 off with our build (`n2 = fine * 127 / 100 + n;`), registers only. Two variables for the scaled bend in
  the two halves give the right instruction order in both, but cost one more saved register. Also worth a test with Sony's compiler.

## fftoa (2026-12-25)
- Matches with `-O2`. SNC orders the operands of `addu` by variable name, so `an`, `cdigit`, `dp`, `ei`, `elen` and `fpos` keep
  their alphabetical order; renaming one can break the match.
- `double t = v;` inside the digit loop keeps SNC from moving the `(int)t` conversion out of the loop, and `eps = eps * 10.0` has to
  stay inside the loop or it is folded into a constant.
- The position of `int elen = m;` (just before `eps` is set) decides the whole stack frame.

## The high-part multiply in tools/gcc33, and _sceSsSndp_calcAddPitch (2026-12-25)

- **Rebuild cc1 after pulling** (undo the old patch first). The extra cycle that session 45 gave to the `mfhi` of a high-part multiply
  was wrong and is gone from gcc33-psp.patch. Everything that names our build in symbols/matches.tsv verifies without it (src/cri 201,
  src/gu 42, src/libs 17, src/libc 5).
- func_0899CC20 matches with our build too now; before it was 74 off. The other five that need Sony's compiler still do.
- _sceSsSndp_calcAddPitch matches with `-frename-registers`; before the fix its best draft was 46 off. `pitch = 0` has to stand in both
  branches, and the scaled bend of the lower half is computed into its own variable before the fine tune is added.
- func_0899CE68 (the MIDI control change handler) matches with `-frename-registers`. Its loops have to hide their count from the
  compiler: `for (i = 0;;) { ...; if (++i >= 32) break; }`. The table byte needs its own variable, and `left` and `right` are
  reused for every step. The last difference was the register of the table address: which variables are shared decides which
  argument register an address prefers. For such a difference, try every way of sharing variables between the steps.
- Drafts tuned with the old timing are misleading: start again from the plainest source.

## The loop threshold in tools/gcc33, and func_0899A0CC (2026-12-25)

- **Rebuild cc1 after pulling** (undo the old patch first). The threshold that decides what loop.c moves out of a loop now counts 32
  more registers, in scan_loop and strength_reduce. func_0899A0CC only matches with 32 or 33 extra; 0, 16, 24, 28, 30, 31, 34 and
  higher values tested all fail. That the extra 32 are the VFPU registers is a guess. All files that verified before still do.
- func_0899A0CC is the sceWave output thread: it decodes or copies 28 samples per voice, steps the fade and mixes 8 voices.
  It needs `-frename-registers -finline-limit=20000`.
- The ADPCM state has to be an array (`short history[2]`). With two named fields the second scheduling pass orders the half-word
  copies differently, which looks like a wrong load timing in the compiler but is not.
- Both channels of the mixer share one temporary for the sum, with the load and the add as separate statements. Two temporaries
  leave a few registers different whatever the clamp looks like.
- copyLooped has to be a macro: as an inline function it advances its own copy of `out`, and the code comes out 6 instructions short.

## __0FRarray_new_general and never-set variables (2026-12-25)

- Matches with SNC `-O2 -g`. After the array header is written the target has `b +3` over an unreachable second jump to the exit.
  That is `if (failed) goto done;` with a local that is never set. SNC reads such a local as `$zero`, and it turns the test into
  a plain branch only after registers are assigned, so the jump behind it stays. A local set to 0 is folded early and leaves nothing.
- So a `b` over an unreachable jump, or a branch that compares `$zero` with itself, means the original tested a variable it never set.
- For the port: give `failed` the value 0 there. It costs the match, but the original always behaves that way.
- It was found with a random generator for the control flow of the few lines that differed (about 200 drafts per second), after
  hand-written variants had not found it.

## First half made readable (2026-12-30)

- All 8 folders of the first half now use the shared types. Long functions are split with `tools/split_long.py`, which only keeps a
  helper when the function still matches.
- Wrong names found on the way: `PopupDialog_SetSelection` (is `PopupDialog_SetLayer`), `Actor_SetPosByName` (is `Actor_FollowFieldPath`)
  and 23 more. In `BattleScene.cpp` the camera's eye was called focus and its target position.
- Two calls passed fewer arguments than the function takes and worked because the register still held the value.
  `BattleUnit_GetBonePos` passes them now. `Chara_GetInfoRank` only matches without, so a port has to add the `kind` there.
- `Actor_Reappear` shows the player twice and never the partner; marked as an original bug.
- A wrong name with the right value compiles to the same bytes, so every batch of flag names was read in the diff.
- Names of locals and parameters can change the code here as well, mostly by breaking a register tie. `BattleUnit_QueueFace` matches with
  `kind` but not with `face` or `faceId`, `BattleHud_DrawSupport` needs its local `z`. When only a rename broke a match, try other names.
- An `int &` output for a value that lived in a register does not match. Struct locals of a split function have to be declared in
  the caller and passed by reference.
- The values of the battle event queues (`BattleUnit_Queue...`) are named after the function that reads them back
  (`BattleUnit_Run...Events`). The last value is a condition everywhere, except in `QueueShot`, where it says whether the camera animation
  plays, and `QueueHit`, where it is not known.
- Wrong names the last read found: `CharaAssets_Release` starts a load (`CharaAssets_StartLoad`), and the costume switch in
  `StatusMenu_GetServantTextId` used character names for costumes 0 to 4.
- Blocks repeated through a file (`CLEAR_EVENT_LISTS`, `SET_ROW`, `COPY_NAME_PARAMS`) became macros: a macro always matches, an inline
  helper often does not.
- The name entry functions that copy all parameters only match when their argument is called `screen`.
