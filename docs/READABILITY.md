# Making the code readable: the plan

Every game function matches, and almost every one has a name. The goal now is code that reads as if it had been written by hand: real
modules, real types, real names, and nothing repeated from file to file. It is also what the PC port needs.

The work has two parts. **Part 1** covers what is the same problem everywhere; it is done once, for the whole game, by one person. **Part 2** is
what needs somebody to read and understand a function; it is done module by module, by two people, with the split below.
The libraries (0896DDD4-0899EFF8) are in neither.

This order saves the most work: 9,567 of the declarations in the sources repeat a function of some module, so cleaning up
one module at a time would open the same files over and over.

## Part 1: the whole game, once (KurigohantoKamehameha)

While a step is in progress nobody else edits game sources. Library work can go on. Each step is checked and pushed on its own.

| Step | What | Size at the start | Status |
|---|---|---|---|
| 1. Format | `format.py` over all game code | 5,758 files; 300 of 300 tried still match | done |
| 2. One language | Compile as C++ with `-O2` where that matches, instead of three settings | 445 of 500 tried match | done |
| 3. Module headers | One struct header and one function header per module (`draft_funcs.py`, `adopt_decls.py`), most used first | 9,567 declarations of 4,214 functions; 1,125 have more than one version; the first 20 modules cover 40% | done |
| 4. Globals | Each global declared once, with its real type, in its module's header | 2,124 declarations of 593 globals, 251 with more than one type | done |
| 5. Vectors | One set of vector types and helpers in `vec.h` and `vec_ops.h` | 348 private helpers | done |
| 6. Shared numbers | Story flags, character, item, skill and sound ids, script and AI conditions (`name_constants.py`) | 138 uses of 79 story flags; the rest not counted yet | done |
| 7. One file per module | Join the functions of a module in address order, in a folder per system (`join_module.py`) | 5,758 files; 248 of 305 tried match when joined as they are | done |

- **Step 3** also removes `funcs.h` and `protos.h`, the old collections that 995 files still use and that conflict with the real headers.
- **Steps 4 and 5** leave state methods (`..._method`), strings (`s_...`) and helpers with a different shape in the sources that use them.
- **Step 6** names only what the code, a string or the game's data proves. The headers are `chara_ids.h`, `se_ids.h`, `story_flags.h`,
  `story_vars.h`, `ai_conditions.h` and `game_flags.h`. Script operation numbers are left for whoever does `script`.
- **Step 7** put 5,175 of the 5,755 functions into 398 module files; 580 still have a file of their own next to their module. Most of these
  match only with their own idea of a struct or a prototype. Once that is cleaned up, `join_module.py --again MODULE` moves them in.
  `symbols/folders.tsv` says which function belongs where.

What part 1 changed in numbers: 978 game files instead of 5,758, declarations of other functions down from 9,567 to 1,529, and lines over 120
characters from 3,158 to 83.

## Part 2: module by module (both)

### The split

By folder, so nobody has to look up addresses. The two halves add up to 6,361 and 6,278 of the counts below. Counts are from
`python3 tools/readability.py` at the start of part 2; run it again to see what is left.

#### First half (KurigohantoKamehameha)

| Folder | Main modules | Files | Functions | Alone | types | protos | raw | unnamed | short | long | Status |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `actor` | `Actor`, `ActorAi`, `ActorAppearance`, `LookAt`, `Player` | 35 | 345 | 20 | 36 | 49 | 90 | 207 | 192 | 3 | flags and modes named, no private views without a reason; `Actor.cpp`, `LookAt` and the AI script read from top to bottom, the rest wherever the leftover check found something |
| `battle` | `Battle`, `BattleUnit`, `BattleHud`, `BattleActions`, `Skill` | 126 | 651 | 96 | 333 | 185 | 202 | 59 | 420 | 18 | flags and modes named, no private views without a reason; read wherever the leftover check found something; the event queues, their structs and lists have proven names |
| `chara` | `Chara`, `CharaPack`, `CharaData`, parameter tables | 39 | 221 | 19 | 72 | 15 | 124 | 40 | 43 | 1 | flags and modes named, no private views without a reason; read wherever the leftover check found something; `Chara_LoadModel` split into steps |
| `dungeon` | `DungeonHud`, `DungeonSelect`, `Minimap`, `DayResult` | 43 | 269 | 23 | 94 | 65 | 257 | 411 | 70 | 5 | flags and modes named, no private views without a reason; read wherever the leftover check found something |
| `event` | `Event`, `EventRes`, `Flag`, `Story` | 30 | 172 | 23 | 25 | 11 | 115 | 67 | 44 | 0 | flags and modes named, no private views without a reason; read wherever the leftover check found something |
| `layout` | `Layout`, `Text`, `Font`, `ScrollBar`, `MenuInput` | 53 | 334 | 28 | 63 | 25 | 113 | 78 | 58 | 1 | flags and modes named, no private views without a reason; read wherever the leftover check found something; `Text_Parse` and `Text_DrawGlyphs` only match in one piece |
| `math` | `Mat4`, `Vec3`, `Angle`, `Geom`, `Random` | 18 | 88 | 10 | 11 | 5 | 78 | 48 | 74 | 0 | flags and modes named, no private views without a reason; read wherever the leftover check found something |
| `menu` | `MyRoom`, `Shop`, `Osioki`, `Sg`, `NameEntry`, `InfoMatrix` and the other screens | 183 | 1274 | 115 | 474 | 360 | 435 | 936 | 327 | 22 | flags and modes named, no private views without a reason; read wherever the leftover check found something; all screens on their real types |

#### Second half (lepoissonauchocolat)

| Folder | Main modules | Files | Functions | Alone | types | protos | raw | unnamed | short | long | Status |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `effect` | `Effect`, `Emitter`, `Particle`, `Trail` | 73 | 354 | 39 | 168 | 58 | 261 | 136 | 244 | 9 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; 1 function left alone (empty, compiled with other flags) |
| `field` | `BgField`, `Field`, `FieldObj`, `Collision`, `Treasure` | 87 | 601 | 47 | 223 | 107 | 477 | 400 | 300 | 4 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; 1 left alone (empty, compiled with other flags) |
| `gfx` | `GameCamera`, `Camera`, `Gfx`, `TexBank`, `Palette`, `Shadow` | 64 | 397 | 29 | 156 | 54 | 154 | 118 | 242 | 12 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; none left alone |
| `model` | `Model`, `Motion`, `Mob`, `MaterialAnim` | 79 | 298 | 55 | 141 | 28 | 51 | 59 | 276 | 4 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; 7 left alone: 6 of `Motion` and one empty function, all compiled with other flags |
| `script` | `Script`, `ScriptOp`, `ScriptTask` | 21 | 94 | 15 | 69 | 519 | 99 | 59 | 356 | 3 | read through; flags and modes named; a few fields and globals still have no proven name; 23 `ScriptOp_*` functions have their own file because of their length |
| `sound` | `Sound`, `SeVoice`, `Movie`, `Atrac` | 24 | 171 | 11 | 48 | 3 | 161 | 162 | 52 | 0 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; 1 left alone (empty, compiled with other flags) |
| `system` | `Save`, `Pak`, `File`, `Heap`, `Task`, `Game`, `Item` | 103 | 486 | 50 | 134 | 45 | 336 | 352 | 197 | 1 | read through; flags and modes named; what is left mostly breaks the match or has no proven name; 8 left alone: 6 compiled with other flags, plus `Lz_Decode` and `Dns_SetKey` |

- **Alone**: functions that still have their own file.
- **types**: structs a source defines for itself. **protos**: game functions a source declares itself. **raw**: raw offsets and
  decompiler names. **unnamed**: `func_...`, `D_...` and fields like `f1C`. **short**: one-letter pointer names. **long**: lines over 120
  characters.
- State of the first half on 2026-12-30, against the start: alone 52 (334), types 416 (1,108), protos 60 (715), raw 52 (1,414),
  unnamed 255 (1,846), short 84 (1,228), long 0 (50). Functions of 100 lines or more: 32, in the second half 33.
- The leftover check of the first half (raw casts and offsets, decompiler names, one-letter parameters and locals) flags 319 of its
  4,239 functions. In the second half the same check flags 627 of 3,551.
- A header belongs to whoever owns the folder of its module.
- `Actor` had its first pass and shows the style. The commands of the AI script are in `ai_script.h`.

### Order

- First half: `actor` (`Actor_RunAiScript`, `Actor_CheckAiCondition` first), `battle`, `chara`, `layout`, then `event`, `dungeon`, `menu` and `math`.
- Second half: `script`, `model` and `gfx`, `system`, then `field`, `effect` and `sound`.

### Steps for one module

1. **Understand it.** Read the constructor first: size, vtable and field order are facts. Then the callers.
2. **Finish the struct.** Replace the private copies that are left, and give pointers their real type instead of `void *` or `int`.
3. **Finish the names.** Parameters and locals say what they are (`actor`, `target`, `speed`; `i` is fine for a counter). Two objects of
   one type are named by their role (`source` and `target`). No `p0`, `temp_v0` or `unitValueValue`. Then `func_...`, `D_...` and `f1C` where the
   code proves a meaning.
4. **Write normal C++.** Raw offsets and tables read by index become structs, casts through `int` go, odd loops become `while` or `for`, and result
   variables that only carry the return value go. Use `rewrite.py` with variants; `insdiff.py` shows what really changed.
5. **Bring in the functions that stayed alone** with `join_module.py --again MODULE`, once they use the shared types.
   It writes nothing when a function that is already in the file would no longer match. What usually keeps a function out is a header
   prototype that differs from the original in argument order, return type or signedness; correct the header and check all callers.
6. **Split what is too long to read** into `inline` helpers with good names, where it still matches.
   `FORCE_INLINE` (game/force_inline.h) works where SNC has stopped inlining. Done: `ScriptOp_Chara`, `ScriptOp_FieldObj`, `ScriptOp_ActorAi`, `ScriptOp_Effect`, `ScriptOp_BattleUnit`, `ScriptOp_FieldScene`, `ScriptOp_Proc`, `ScriptOp_Params`, `ScriptOp_Field`, `ScriptOp_Event`, `ScriptOp_Battle`, `ScriptOp_Motion`, `ScriptOp_Control`, `ScriptOp_Sound`, `ScriptOp_Flow`, `ScriptOp_RenderTask`, `ScriptOp_Memory`, `ScriptOp_Model`, `ScriptOp_ExtData`, `ScriptOp_MobCtrl`, `ScriptOp_Game`, `ScriptOp_Save`. All long script functions are split; what is still long is only the list of cases.
   In `script`, `model`, `gfx`, `field`, `effect` and `sound` every other function over 100 lines has been tried too. Still long because
   most of their blocks only match in place: `Particle_BuildMatrix`, `Gfx_RecolorClut`, `GfxCmd_RunTiledImage`, `Model_BuildDrawLists`,
   `Proc_UpdateCollisions` and `GameCamera_UpdateFollow`. `RenderQueue_Run`, `ScriptContext_GetVarPtr` and four in `Area.cpp` are plain switches.
   In the first half every function over 100 lines has been tried with `split_long.py`: 93 are down to 32. The rest are switches, state
   machines and functions whose blocks only match in place (`Text_Parse`, `Text_DrawGlyphs`, `InfoMatrix_Draw`, `BattleUnit_GetEffectMatrix`).
   A long `switch` that only picks numbers reads better as a table: a small macro per row always matched.
7. **Name the module's own flags, modes and states** in its header. Done: the whole second half (`gfx`, `model`, `effect`, `field`, `sound`, `system` and `script`), together with every place in the
   second half that uses their numbers. The numbers of the graphics library are in `gu.h`, video memory offsets in `vram.h`. Read the
   diff after a replacement: a wrong name with the right value compiles to the same bytes, so the checks cannot see it.
   For every folder: heap numbers (`Heap_Get(HEAP_GAME)`) are in `heap_funcs.h`, pad buttons and their states in `pad.h`, file load flags in
   `file_funcs.h`, and the volume, pan and channel numbers of `Sound_*` calls in `sound.h`.
   Who an actor is (`Actor_FindByKind(ACTOR_KIND_PLAYER)`) is in `actor_kinds.h`, the bits of `aiEvents` in `ai_events.h` and the last fade step
   in `actor_fade.h`; done in both halves.
   The first half can use `field_obj.h`, `field_scene.h`, `collision.h`, `battle_param.h` and `game_flags.h` for the same numbers. Bare on
   purpose, because nothing proves a meaning: field flags `0x400` and `0x40000`, battle flags `0x8000` and `0x200000`,
   game flags `0x100` and `0x280000`, actor flags `0x1`, `0x10`, `0x400`, `0x80000` and `0x10000000`, actor options, script operation numbers,
   item icon kinds and area numbers.
   First half: done in `battle.h`, `battle_unit.h`, `battle_hud.h`, `battle_param.h`, `actor_flags.h`, `fade_rect.h`, `skill_icon.h`,
   `mob.h` and others. Bare on purpose there as well: battle flags `0x8`, `0x10` and `0x1000`, ailments `0x1`, `0x2`, `0x20` and `0x40`.
8. **Read it once more from top to bottom**, format, check, push, and update the Status column.
   First half: every function the leftover check flagged has been read and its names corrected, module by module. Functions without a
   flag were not read line by line, except in the files named in the Status column.
   Done: the whole second half (`sound`, `system`, `model`, `effect`, `gfx`, `field` and `script`). Mistakes the original game makes are marked with `// Original bug:`, so
   a port can decide whether to keep them (`git grep "Original bug"`).
   The wrong names the second half had listed (`Chara_GetSlot`, `Sound_StopStream`, `NameEntry_IsDone` and 20 more) are corrected,
   and the functions that returned nothing although their callers use the result return it now (`MyRoom_CheckMotionStop`, `Chara_GetKind`,
   `Number_CountDigits`, `StringList_Load`); `Backlog_Push` really returns nothing.

### When a module is done

- `readability.py` shows 0 for raw, short and long, and `format.py --check` reports nothing.
- One struct and one function header; no source declares a function that has a header.
- No bare number whose meaning is known.
- Someone who does not know the game can say what each function does from its text alone.

What the match forces stays, and is listed under "Left on purpose". Give up on a function after two or three tries and go on.

## Comments

A good name beats a comment, and most functions need none. Write one only for what the code cannot say itself:

- why an odd line is there: `// The match depends on this name`
- what a proven but unclear number or rule means in the game
- a quirk or bug of the original that a port must keep, or should know about

Keep them short: one `//` line, two at most, up to 100 characters. No block comments, banners, file headers, addresses, guesses or
commented-out code, and nothing that repeats the code. `guard.py` checks the form.

## Checks before every push

Run these side by side; together they take one to two minutes.

- `python3 tools/verify_changed.py`; it also recompiles every source that includes a changed header. With `--all` it takes a few minutes.
- `python3 tools/guard.py` and `python3 tools/build.py` (must print OK; it does not compile the C, so it does not replace the others).

## Working together

- Pull before each step and push the same day.
- In part 2, stay out of the other half. Before changing a struct that belongs to the other person, tell them.
- If you learn what a function or field in the other half does, tell its owner.

## What the Actor pass taught

- Names can change the code: SNC orders some operands by the name of the variable. If a rename breaks a match, try another
  name before anything else (`Actor_SpawnFootprints` needs `offset`, not `height`).
- `bool` and `unsigned char` parameters: with an `int` in the prototype the caller stops masking, or the function does. Use `unsigned char`
  in the shared header and a `bool` variable in the caller.
- Functions that take any kind of vector use `AnyVec3 *` (`void`) in the header, and convert it to a typed pointer on their first line.
- A function that returned the result of its last call is usually `void`. `draft_funcs.py` shows this: the callers say `void`.
- Wrappers such as `Actor_SetLookAtMode(actor, mode)` seemed to ignore a parameter, because it was already in the right register. Pass it on.
- The same field name can mean different things: `action` in `Battle` files is not an actor's action id. Limit `name_constants.py` with
  `--files` and read its diff.
- A whole-file rename of `a` also hits small vector helpers in the same file. Read the diff.
- Typing a field of a shared struct can break files that relied on the old type, so run `verify_changed.py` before going on.

## Left on purpose

| File | Why |
|---|---|
| `GameCamera_...` files, `Shadow_DrawOnGround`, `ScreenBreak_Build...` | Own vector types and prototypes; the shared ones change registers or the order of loads |
| `RenderTask`, `RenderTask_DrawNameText`, `RenderTask_DrawScreenFrame` | Declare some draw functions with the floats first; the match depends on the parameter order |
| `Effect_Setup`, `EffectList`, `Trail_BuildVertices`, `Particle_CheckVisibleScreen`, `EffectBone_MoveParticles` | Own views of the shared structs; bit fields and copies compile differently |
| `BgPartList_...`, `BgAnimPartList_...` | The private type is part of the C++ name of the function |
| `ScriptOp_ActorAi` | Has its own `NavGrid_...` prototypes; with the shared ones a result is sign-extended |
| `ScriptOp_Game`, `ScriptOp_Save` | Stay C; as C++ they do not match. `ScriptOp_Game` declares the `MyRoom_...` functions itself, whose header has `bool` |
| `BattleUnit_ResetWeapons` | Declares four actor functions itself; with the shared prototypes a saved register disappears |
| `StatusList_GetFlags` | The switch only matches in its odd shape |
| `Actor_ResolvePosition` | Its own vector type in the parameter list; a pointer copy changes the order of a load and a store |
| `Script_AttachFile`, `Script_LoadFile` | The code base is read twice through a `volatile` pointer, and the names `start`, `base`, `exit` decide the operand order |
| `Proc` | The test for resting actors stands in it four times; as an `inline` helper, in any shape, it changes the code |
| `ScriptOp_Chara` | Declares `CharaPack_Spawn` itself; it only matches when two arguments are `int`, its other callers need `unsigned char` |
