# Making the code readable: who does what, and how

Every game function matches, and almost every one has a name. This is the last pass: the code should read as if it had been written by
hand, and be ready for a PC port. `Actor` is finished and is the example to follow: `include/game/actor*.h` and `src/Actor*`.

The split below replaces the one in [NAMING.md](NAMING.md) for everything except its history and its notes on shared types.
The libraries (0896DDD4-0899EFF8) are not part of it.

## The split

Cut so that both halves have the same amount of work, and at points where few modules are cut in two. Counts are from
`python3 tools/readability.py` at the start; run it again to see what is left.

### First half: 08804000-088D4594 (KurigohantoKamehameha)

| Packet | Range (end not included) | Main modules | Files | types | protos | raw | unnamed | short | long | Status |
|---|---|---|---|---|---|---|---|---|---|---|
| P1 | 08804000-0882BDB4 | `LookAt`, `Chara`, `CharaPack`, `Flag`, `CharaData`, `Save`, `Item` | 719 | 187 | 906 | 303 | 270 | 267 | 118 | open |
| P2 | 0882BDB4-08841F10 | `Battle`, `GameCamera`, `BattleUnit`, `BattleEffectLoader`, `BattleEffect`, `BattleProp`, `EffectBone` | 289 | 153 | 526 | 115 | 38 | 167 | 216 | open |
| P3 | 08841F10-088714CC | `BattleUnit`, `Battle`, `BattleHud`, `FieldMap`, `BattleCmd`, `CharaId`, `BattleFade` | 435 | 243 | 945 | 99 | 99 | 317 | 417 | open |
| P4 | 088714CC-08889AAC | `InfoMatrix`, `Gallery`, `EquipMenu`, `ItemMenu`, `InfoMatPop`, `PopupDialog`, `EventUI` | 320 | 194 | 752 | 136 | 204 | 93 | 227 | open |
| P5 | 08889AAC-088A366C | `Sg`, `NameEntry`, `Osioki`, `MainMenu`, `SaveMenu`, `OptionMenu`, `ScrollBar` | 450 | 191 | 838 | 181 | 166 | 81 | 174 | open |
| P6 | 088A366C-088BFE20 | `Shop`, `Layout`, `StatusMenu`, `DungeonMenu`, `MenuInput`, `Equip`, `Title` | 459 | 186 | 638 | 86 | 207 | 151 | 191 | open |
| P7 | 088BFE20-088D4594 | `MyRoom`, `DungeonHud`, `DungeonSelect`, `DayResult`, `Select`, `Minimap`, `Choice` | 294 | 134 | 670 | 262 | 763 | 183 | 213 | open |

### Second half: 088D4594-089A67AC (lepoissonauchocolat)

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
- `Actor` files are in the counts, but are done. What is left in them is mostly `protos` of other modules, which go when those get a header.

### Order

Work module by module, not file by file. Start with the modules that others call the most, because their headers clean up both halves:

- First half: `Battle` with `BattleUnit` and `BattleHud` (P2, P3), `LookAt` and `Chara` (P1), `Layout` and `MenuInput` (P6), then the menus.
- Second half: `Script` with the `ScriptOp_*` files (P11), `Model`, `Camera` and `Gfx` (P8, P9), `Task` and `RenderTask` (P10, P11), then
  `BgField`, `FieldObj`, `Event` and the effects.

## Steps for one module

`X` is the module, for example `LookAt`. After every step the files still match, so each step can be pushed on its own.

1. **Look at it.** `python3 tools/readability.py --by file 'X_*'` lists what is wrong where. Read the constructor first: its size, vtable and
   the order of its fields are facts.
2. **Format.** `python3 tools/format.py 'src/X_*'`. Do this first: everything after it is easier to read in a diff. Push it alone.
3. **One struct.** Move private copies onto the shared type: `adopt_types.py`, `adopt_class.py`, `adopt_vectors.py`, `adopt_globals.py`, then by
   hand with `rewrite.py`. Give pointers in the struct their real type instead of `void *` or `int`.
4. **One function header.** `python3 tools/draft_funcs.py X --base game/x.h > include/game/x_funcs.h` drafts it. Where callers and
   definition disagree it lists every version; pick the right types, delete the `?` lines, and give parameters real names. Then
   `python3 tools/adopt_decls.py game/x_funcs.h --base game/x.h` puts it into every file that uses it, in both halves.
5. **Named numbers.** Flags, modes, states and ids become `#define`s in `include/game/x_flags.h` (see `actor_flags.h`, `actor_actions.h` and
   `game_flags.h`). `name_constants.py` puts them in, only where its pattern points. Name a bit only when the code that sets it or tests
   it proves what it means.
6. **Real names.** Parameters and locals say what they are: `actor`, `target`, `speed`; `i` is fine for a counter. No `p0`, `temp_v0`, `a1` or
   `unitValueValue`. Two objects of one type are named by their role (`source` and `target`, `first` and `second`).
7. **Normal C.** Rewrite what still looks like decompiler output: raw offsets become fields, casts through `int` go, do-while loops with
   a check in front become `while` or `for`, and result variables that only carry the return value go. Use `rewrite.py` with
   variants. If it stops matching, `insdiff.py` shows only the instructions that really changed.
8. **Last names.** `func_...`, `D_...` and `f1C`, where the code proves a meaning. Otherwise leave them.
9. **Format again**, run the checks, push, and write the date in the Status column when the packet is done.

## When a module is done

- `readability.py --by file 'X_*'` shows 0 for raw, short and long, and `format.py --check 'src/X_*'` reports nothing.
- One struct and one function header. A private type stays only when the match needs it, and is listed under "Left on purpose".
- No source declares a function of the module itself.
- Someone who does not know the game can say what each function does from its text alone.

## Checks before every push

Run these side by side; together they take one to two minutes.

- `python3 tools/verify_changed.py`
- After a header change: `python3 tools/verify_headers.py game/X.h ...`. With many includers, split it: `--part 0/4`, `--part 1/4` and so on.
- `python3 tools/guard.py` and `python3 tools/build.py` (must print OK; it does not compile the C, so it does not replace the others).

## Working together

- Pull before each step and push the same day. `adopt_decls.py` and header changes also touch files in the other half; the owner of the
  module may do that without asking, as long as every file still matches.
- Do not format or rewrite files in the other half beyond that. Reformatted files are where conflicts hurt most.
- Before changing a struct that belongs to the other person, tell them.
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
- Give up on a file after two or three tries, put it in the list below and go on.

## Left on purpose

| File | Why |
|---|---|
| `ScriptOp_19` | Has its own `Act`; with the shared `Actor` the saved registers change |
| `BattleUnit_ResetWeapons` | Declares four actor functions itself; with the shared prototypes a saved register disappears |
| `StatusList_GetFlags` | The switch only matches in its odd shape |
| `Actor_ResolvePosition` | Its own vector type in the parameter list; a pointer copy changes the order of a load and a store |
