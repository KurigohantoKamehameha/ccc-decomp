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
| 7. One file per module | Join the functions of a module in address order, in a folder per system | 5,758 files; 248 of 305 tried match when joined as they are | open |

- **Step 3** also removes `funcs.h` and `protos.h`, the old collections that 995 files still use and that conflict with the real headers.
- **Steps 4 and 5** leave state methods (`..._method`), strings (`s_...`) and helpers with a different shape in the sources that use them.
- **Step 6** names only what the code, a string or the game's data proves. The headers are `chara_ids.h`, `se_ids.h`, `story_flags.h`,
  `story_vars.h`, `ai_conditions.h` and `game_flags.h`. Script operation numbers are left for the packet that owns `ScriptOp`.
- **Step 7** gives the biggest change for the reader: one function per file is how matching works, not how anybody writes code. Most of
  the functions that failed the trial should fit once steps 2 to 5 have removed clashing declarations. The tools come first, because
  `symbols/matches.tsv` and the checks expect one function per file. Start with one small module (`FieldTrigger`: 19 of 19 matched), then `Actor`,
  then the rest. A function that only matches alone keeps its own file in the module's folder.

## Part 2: module by module (both)

### The split

Cut so that both halves have the same amount of work, and at points where few modules are cut in two. Counts are from
`python3 tools/readability.py` at the start; run it again to see what is left.

#### First half: 08804000-088D4594 (KurigohantoKamehameha)

| Packet | Range (end not included) | Main modules | Files | types | protos | raw | unnamed | short | long | Status |
|---|---|---|---|---|---|---|---|---|---|---|
| P1 | 08804000-0882BDB4 | `LookAt`, `Chara`, `CharaPack`, `Flag`, `CharaData`, `Save`, `Item` | 719 | 187 | 906 | 303 | 270 | 267 | 118 | open |
| P2 | 0882BDB4-08841F10 | `Battle`, `GameCamera`, `BattleUnit`, `BattleEffectLoader`, `BattleEffect`, `BattleProp`, `EffectBone` | 289 | 153 | 526 | 115 | 38 | 167 | 216 | open |
| P3 | 08841F10-088714CC | `BattleUnit`, `Battle`, `BattleHud`, `FieldMap`, `BattleCmd`, `CharaId`, `BattleFade` | 435 | 243 | 945 | 99 | 99 | 317 | 417 | open |
| P4 | 088714CC-08889AAC | `InfoMatrix`, `Gallery`, `EquipMenu`, `ItemMenu`, `InfoMatPop`, `PopupDialog`, `EventUI` | 320 | 194 | 752 | 136 | 204 | 93 | 227 | open |
| P5 | 08889AAC-088A366C | `Sg`, `NameEntry`, `Osioki`, `MainMenu`, `SaveMenu`, `OptionMenu`, `ScrollBar` | 450 | 191 | 838 | 181 | 166 | 81 | 174 | open |
| P6 | 088A366C-088BFE20 | `Shop`, `Layout`, `StatusMenu`, `DungeonMenu`, `MenuInput`, `Equip`, `Title` | 459 | 186 | 638 | 86 | 207 | 151 | 191 | open |
| P7 | 088BFE20-088D4594 | `MyRoom`, `DungeonHud`, `DungeonSelect`, `DayResult`, `Select`, `Minimap`, `Choice` | 294 | 134 | 670 | 262 | 763 | 183 | 213 | open |

#### Second half: 088D4594-089A67AC (lepoissonauchocolat)

| Packet | Range (end not included) | Main modules | Files | types | protos | raw | unnamed | short | long | Status |
|---|---|---|---|---|---|---|---|---|---|---|
| P8 | 088D4594-088EFFC0 | `FieldObj`, `Event`, `EventRes`, `Mob`, `Poem`, `Gfx`, `GfxCmd` | 483 | 170 | 516 | 623 | 408 | 311 | 297 | open |
| P9 | 088EFFC0-0890B0F4 | `Model`, `Shadow`, `Camera`, `Palette`, `TexRef`, `TexBank`, `MaterialAnim` | 339 | 163 | 389 | 117 | 96 | 291 | 231 | open |
| P10 | 0890B0F4-089194FC | `Sound`, `Movie`, `SeVoice`, `Task`, `BlockHeap`, `MovieVideo`, `MovieAudio` | 358 | 119 | 430 | 393 | 405 | 143 | 175 | open |
| P11 | 089194FC-08947948 | `ScriptOp`, `RenderTask`, `Emitter`, `ScriptTask`, `Mat4`, `Random`, `Layout` | 341 | 190 | 1323 | 267 | 182 | 611 | 252 | open |
| P12 | 08947948-08959190 | `Particle`, `Effect`, `Backlog`, `EffectSystem`, `EffectModel`, `ScreenBreak`, `EffectPack` | 365 | 155 | 601 | 264 | 122 | 211 | 220 | open |
| P13 | 08959190-0896D524 | `BgField`, `Field`, `FieldScene`, `FieldEffect`, `EffectSlots`, `FieldScreen`, `FieldDialog` | 525 | 168 | 911 | 449 | 288 | 247 | 246 | open |
| P14 | 0896D524-089A67AC | `List`, `CharTable`, `SaveData`, `NameEntry`, `Shop`, `IntRing`, `Crt` | 381 | 58 | 122 | 382 | 223 | 256 | 181 | open |

- **types**: structs a source defines for itself. **protos**: game functions a source declares itself. **raw**: raw offsets and
  decompiler names. **unnamed**: `func_...`, `D_...` and fields like `f1C`. **short**: one-letter pointer names. **long**: lines over 120
  characters.
- A module belongs to whoever owns most of its functions, even where a few lie in the other half. Its headers do too.
- `Actor` had its first pass and shows the style. Its two big AI functions, the bare AI conditions and some short names are still open.

- The counts are from before part 1. Run `readability.py` again when part 1 is done; if the halves are no longer equal, move a packet.

### Order

- First half: the rest of `Actor` (`Actor_RunAiScript`, `Actor_CheckAiCondition`), then `Battle`, `BattleUnit` and `BattleHud` (P2, P3), `LookAt` and
  `Chara` (P1), `Layout` and `MenuInput` (P6), then the menus.
- Second half: `Script` with the `ScriptOp_*` files (P11), `Model`, `Camera` and `Gfx` (P8, P9), `Task` and `RenderTask` (P10, P11), then `BgField`,
  `FieldObj`, `Event` and the effects.

### Steps for one module

1. **Understand it.** Read the constructor first: size, vtable and field order are facts. Then the callers.
2. **Finish the struct.** Replace the private copies that are left, and give pointers their real type instead of `void *` or `int`.
3. **Finish the names.** Parameters and locals say what they are (`actor`, `target`, `speed`; `i` is fine for a counter). Two objects of
   one type are named by their role (`source` and `target`). No `p0`, `temp_v0` or `unitValueValue`. Then `func_...`, `D_...` and `f1C` where the
   code proves a meaning.
4. **Write normal C++.** Raw offsets and tables read by index become structs, casts through `int` go, odd loops become `while` or `for`, and result
   variables that only carry the return value go. Use `rewrite.py` with variants; `insdiff.py` shows what really changed.
5. **Split what is too long to read** into `inline` helpers with good names, where it still matches.
6. **Name the module's own flags, modes and states** in its header.
7. **Read it once more from top to bottom**, format, check, push, and update the Status column.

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

- `python3 tools/verify_changed.py`
- After a header change: `python3 tools/verify_headers.py game/X.h ...`. With many includers, split it: `--part 0/4`, `--part 1/4` and so on.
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
- Typing a field of a shared struct can break files that relied on the old type, so run `verify_headers.py` before going on.

## Left on purpose

| File | Why |
|---|---|
| `ScriptOp_19` | Has its own `Act`; with the shared `Actor` the saved registers change |
| `BattleUnit_ResetWeapons` | Declares four actor functions itself; with the shared prototypes a saved register disappears |
| `StatusList_GetFlags` | The switch only matches in its odd shape |
| `Actor_ResolvePosition` | Its own vector type in the parameter list; a pointer copy changes the order of a load and a store |
