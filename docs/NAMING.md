# Naming and shared types: who does what

The naming is done in both ranges. The work now is making the code readable, with a new split: see [READABILITY.md](READABILITY.md).

The game code is split at 0x088BD700, where the 2D layout framework ends and the dungeon UI begins. Half of the
code is on each side. "Unnamed fields" counts names such as `f1C`, once per file that uses them.

## Range A: 0x08804000-0x088BD700 (KurigohantoKamehameha)

| Packet | Range (end not included) | Contents | Unnamed functions | Files with their own structs | Unnamed fields | Status |
|---|---|---|---|---|---|---|
| A1 | 08804000-08820C00 | Characters and models | 421 | 268 | 759 | done: 4 / 156 / 49 left |
| A2 | 08820C00-08838D00 | Character and parameter tables, battle rules | 301 | 160 | 558 | done: 1 / 84 / 20 left |
| A3 | 08838D00-08858000 | Battle | 380 | 204 | 1075 | done: 0 / 131 / 37 left |
| A4 | 08858000-08871600 | Battle HUD and battle units | 176 | 132 | 380 | done: 0 / 51 / 6 left |
| A5 | 08871600-0888D75C | Menu screens: advice to main menu | 281 | 180 | 454 | done: 0 / 107 / 52 left |
| A6 | 0888D75C-088B6300 | Menu screens: mission to status menu | 373 | 272 | 657 | done: 0 / 169 / 42 left |
| A7 | 088B6300-088BD700 | 2D layout framework | 218 | 122 | 182 | done: 0 / 35 / 9 left |
| | | **Total** | **2150** | **1338** | **4065** | |

The counts in range A are from the start of the work; Status gives what is left in the same three columns (in total 5 functions,
733 files and 215 field uses). The 5 functions:

- `func_08806800` stores a script operand in `g_Save.f7C`, which nothing else reads.
- `func_08806D18` answers one script opcode (field flags 0x400 and 0x40000, or the party is down).
- `func_0881037C` fills five words of `LookAt` that no `LookAt` function reads.
- `func_0881F7B8` only returns 1.
- `func_08821E40` tests for character ids 47 to 56, which count as servants but are treated differently from them in battle.

Names ending in `Stub` are empty functions, named after the function that calls them. Names ending in `Trap` are endless loops after the
function they are named after. `Flag1`, `Group6F` and similar numbers mean that the code proves the test but not its meaning.

About four fifths of the unnamed field uses are in files with private structs, which the tools below could
not move to a shared type because the code changed, the layout did not fit or the shared type is unknown.

Tools written for this pass, all of which keep only exact matches: `adopt_class.py` (a whole module onto one struct), `adopt_globals.py`
(private copies of `g_Save` and similar), `raw_fields.py` (raw offsets into fields), `name_copies.py` (private copies take the shared
field names), `tidy.py` (layout and parameter names), `plain_types.py` (decompiler type names into C types), `name_module.py` (private fields of
a whole module from a list of names) and `rename_private.py` (the same per struct, from lines of `SOURCE STRUCT f1C=name`). A name can
match and still be wrong, so check what each file's struct is first.

## Range B: 0x088BD700-0x089A67AC (lepoissonauchocolat)

| Packet | Range (end not included) | Contents | Unnamed functions | Files with their own structs | Unnamed fields | Status |
|---|---|---|---|---|---|---|
| B1 | 088BD700-088D5C00 | Dungeon UI | 234 | 239 | 682 | done: 0 / 90 / 6 left |
| B2 | 088D5C00-088E0000 | Events and field gimmicks | 169 | 126 | 271 | done: 0 / 31 / 2 left |
| B3 | 088E0000-08900000 | Engine: heaps, fonts, text, textures, camera, models | 420 | 327 | 747 | done: 0 / 128 / 13 left |
| B4 | 08900000-0891A000 | Engine: files, pad, sound, movies, saves | 391 | 307 | 484 | done: 0 / 109 / 17 left |
| B5 | 0891A000-0893AE00 | Script opcodes and script VM | 36 | 74 | 351 | done: 0 / 27 / 6 left |
| B6 | 0893AE00-08959000 | Dialog box, 3D asset loaders, backlog | 581 | 327 | 768 | done: 2 / 164 / 29 left |
| B7 | 08959000-0896DDD4 | Field and dungeon runtime, game flow | 479 | 208 | 558 | done: 1 / 88 / 13 left |
| B8 | 0899EFF8-089A67AC | List and Task template instances | 336 | 234 | 131 | done: 0 / 27 / 20 left |
| | | **Total** | **2646** | **1842** | **3992** | |

The counts in range B are from the start of the work; Status gives what is left in the same three columns (in total 3 functions,
664 files and 106 field uses). What is left is there for a reason, and none of it blocks work on other packets:

- Functions still called `func_...` have no string, caller or data that proves what they do.
- Private structs stay where inline methods, constructors, bit-fields or templates decide the match, where the shared type gives
  different code, or where nothing shows which shared type the object is.
- Fields still called `f1C` are only cleared, copied or passed on in the matched code. About three quarters of them are in private structs.

Shared types from range B that range A can use too: `game_camera.h` (`g_Camera` points to a `GameCamera`, which contains a `Camera`),
`script_context.h` (`g_ScriptContext`), `field_scene.h`, `field_obj.h`, `effect.h`, `event.h`, `event_res.h`, `model.h` with
`model_data.h` (the file) and `model_parts.h` (draw lists and tweens), `render_task.h`, `mob_layout.h`, `gfx_cmds.h`, `gfx_vertex.h`,
`color.h`, `key_anim.h`, `value_anims.h` and `screen_state.h`.

Names corrected on the way, in case old notes still use them: a model's *textures* were called materials and its *materials* shapes; an
effect's rotation and scale were swapped; and five lists in `EventRes` were named after the wrong kind of file. Also swapped: an emitter's
shape and direction keys (types and functions too) and an effect model's motion and UV animation. `Effect.camera` is now `lights`,
`EffectPack` files and textures are now `textures` and `effects`, `RenderTask.text` and `.font` are `data` and `param`, and `GameFlow`'s
`sceneFactory` and `phaseFactory` are `onClose` and `onOpened`. `BgField`'s two model lists at 0x138 and 0x144 were called parts and are now
`mainModels` and `frontModels`; what was called drawing model shadows draws the front models. `Battle.bgmId` is `battleArea`, `FieldScene`'s
battle parameters are named as in `Battle`, and the effect functions `DeleteByKey` and `DeleteFirstById` are `DeleteByTarget` and `DeleteByKey2`.
`Texture.flags` and `.f4` are the image and palette counts, `LayoutResEntry.offsets` and `.data` are `used` and `scripts`, `Collision.map` is
`useGrid`, `FieldObj.modelInstance` is `vars` (the model is its first entry), `Mob_CreateVars` is `LayoutRes_CreateVars` and
`GfxCmd_PushType1` is `GfxCmd_PushSprite`.
`MyRoomParam.page` is `cursor`, `DungeonMenu.chara` is `skillRow`, `DungeonSelect.cursor` and `.requestFloor` are `requestArea` and
`requestEntry`, `DungeonHud.layout` and `.mob` are `statusMob` and `logMob`, and `PoemTask.done` and `.effect` are `finished` and
`ownsEffects`. `Poem` mixed up fields of `PoemTask` and is now laid out on its own; the minimap's icon list is `MinimapMarks`, not `Minimap`.
`Event.busy` is `state` and `.skipSubs` is `keepActorsVisible` (the setter too), and `Event_SetPictureBlend` is
`Event_SetPictureNegatePriority`. In the AI parameters the pause minimum is at 0x2C and the maximum at 0x30 (they were swapped in
`Actor_UpdateAi`). They are now `ActorAiParams` (`game/actor_ai_params.h`); `Actor` also has typed `rules` (`ActorRule`), `motionSet`,
`lookPose` and `costumePack`, and its flag bits are named in `game/actor_flags.h`.
`List_Init`, `List_Release` and `List_PushBack` were the constructor, destructor and add-child of `Task`, and `g_TaskList` the
root task: they are now `Task_Ctor`, `Task_Dtor`, `Task_AddChild` and `g_RootTask`. `SaveDialog_GetMode` and
`Install_GetPhase` return the result of the PSP dialog (`..._GetResult`), `SaveDialog_SetupMode4/7` set up loading and deleting,
and `Sound.masterVolume` only scales the music (`bgmVolume`).
`EventUI_IsShown` tells whether the picture has closed (`EventUI_IsFinished`), `PtrList_NewOrFail` belongs to `IntRing`, and
`EventRes_AddEntry` is `EventRes_AddMotionStart`. The common base of `FieldState`, `TitleState` and the other game states is `FlowState`. `Actor.model` (0x8DC) is
the actor's `MotionSet` and is now `motionSet`. The first list link (offset 4) is `next`: `DListNode.next`/`prev` were swapped, and so were the names
`DList_InsertAfter` and `DList_InsertBefore`.

Range B skips the libraries (0896DDD4-0899EFF8). B8 is mostly copies of a few templates. The line between B3 and B4 is
approximate: finish the file you are in.

## Shared types first

Almost everything uses these, so settle them before the packets. Until then, neither side adds new copies.

| Type | Owner |
|---|---|
| Vectors and matrices (`game/vec.h`, done in both ranges), `Actor` (`game/actor.h`, done in range A), `Battle` (`game/battle.h`, `game/battle_unit.h`, `game/unit_events.h`, done in range A), `Layout` (`game/layout.h`, done in both ranges) | A |
| `Script` (done; the struct is in `game/script_state.h`, `Actor` contains two; include `game/script.h` to call `Script_*`), `Surface`, camera, `Task`, lists | B |

Vectors: use the types in `include/game/vec.h`. `W` means the last words are integers, and `A` means aligned to 16 bytes, which
changes the compiled code, so the two are not interchangeable. The aligned types do not exist in the old C++ dialect
(`-Xc=cp`). `python3 tools/adopt_vectors.py` converts any new private copies and checks each file it changes.

`Actor` (`include/game/actor.h`) is 0x1C10 bytes, as in the game's own `Mem_New(0x1C10)`. `tools/adopt_types.py --type Actor`
moves private copies onto it, and `tools/rename_field.py game/actor.h Actor f14=id` renames a field in the header and in
every source that uses it. Both compile what they change and keep only exact matches. They work for the other shared types too.
Range A is converted. Still private there: `Chara_SetDeathTextures` (a texture set, not an actor), `BattleEvent_UpdateDisplay` (needs
virtual functions), and `Actor_UpdateWorldMatrix`, `Actor_PruneStepEffects`, `Actor_UpdateLookPose` and `Actor_ResetAi`, whose own constructors or value
methods are part of the match. In range B, `Field_LoadFld` and the `ScriptOp_*` files still define their own `Actor`; run the tool with
`--from 088BD700` for those that are really actors.

`actor.h` also holds the parts of an actor: `ActorSettings`, `ActorTextures`, `ActorFade` and `ActorLink`; its `model` is the shared `Model`.
`g_ActorMgr` is four `Actor` objects used as list heads (`game/actor_flag_groups.h`). The script state is in `game/script_state.h`.
Equal offsets do not prove that a struct is an actor: cameras and battle units have fields at the same places. Check what the
callers pass.

`Battle` is 0x45C bytes (built by `Battle_Ctor`), a `BattleUnit` 0x1390 (`BattleUnit_Ctor`) and a `BattleSide` 0x10C
(`BattleSide_Ctor`). `tools/adopt_battle.py` converts the three together, because they point to each other. A private struct whose inline
methods are part of the match becomes a view, `struct BattleView : Battle { ... }`, that adds methods and no fields.

The unit's lists (0xE8, 0x11D4-0x1244, 0x125C, 0x1378, 0x137C) have one event struct each in `game/unit_events.h`; the
constructor allocates every list's first node, and those sizes confirm all 32 structs. Include `unit_events.h` before
`battle.h` to get the lists typed; with `battle_unit.h` alone they are plain ints. `#define BATTLE_UNIT_ARRAY` before
`battle.h` turns `Battle.units` into a small array class with `At()` and `Has()`, which some functions need to match. Read
and write shared fields by name: a cast to a private struct at the field's address (`(*(T *)&s->f3E4).a`) often makes the
compiler keep that address in a register and no longer matches.

Still private, because their own unions, operators or constructors decide the match: `BattleUnit_ApplySkill`, `Battle_GetSide`,
`Battle_GetAxis`, `BattleHud_DrawCmdPanel`, `BattleUnit_ApplyHit`, `BattleUnit_MoveTo`, `BattleUnit_ClearTurnEffects`, `BattleUnit_TickStun`. `Battle.hud`
is a `BattleHud` (`game/battle_hud.h`, 0xAF0 bytes, built by `BattleHud_Init`), the 2D layouts and counters of the battle screen.
`Battle.camera` (formerly `table`) is a `BattleCameraData` (`game/battle_camera.h`), the camera data file that
`Battle_Enter` loads: default views, single keys, two-key moves and the shot list. `BattleHud_DrawUnitPanel` and `BattleHud_DrawHelp` only match with a private view of the HUD.

A `Layout` is 0x60 bytes: a `Mob` followed by the parts, the running motion and the position. `game/layout.h` has the struct,
its `LayoutPart` (0x30) and `LayoutBind`; `game/mob.h` the `Mob` base, whose `layout` member is a `Script` because motions are
scripts; `game/mob_part.h` the script task seen as a layout part. `game/layout_funcs.h` has the real prototypes of the
framework. It conflicts with `funcs.h` and `protos.h`, so files that need those include `layout.h` and declare what they call.
Its three `bool` functions are only declared as such after `#define LAYOUT_BOOL`, since the old C++ dialect has no `bool`.
The byte at 0x50 is `shared`, not a visibility flag. `tools/adopt_layout.py` converts private copies.
Still private: `ItemMenu_Update` and `BattleHud_DrawSupport` (the indicator's position copy needs its own type).
`Layout_PlayMotion` still needs a `volatile` read of `motion`.

## Working rules

1. Write "in progress" in the Status column and push that before starting a packet; write "done" at the end.
2. The owner of the address names the function, even when the callers are in the other range. If you find out what
   a function in the other range does, tell its owner.
3. Pull before every rename batch, keep batches small (about 50 names) and push them the same day. A rename also
   changes callers in the other range, so long-lived local changes will conflict.
4. A shared struct belongs to whoever owns the code that creates it. Say so before changing a header the other person
   uses.
5. Name only what the code or data proves (strings, asset paths, callers). Leave the rest as `func_...` or `f1C`.
6. Function names are `Module_Verb`, for example `MainMenu_Release`; fields are camelCase, for example `partCount`.

## Order inside a packet

1. `python3 tools/name_evidence.py --out DIR --module NAME` collects the evidence.
2. Name the functions: a list of `ADDRESS NAME` lines, then `tools/rename.py LIST` and `tools/split.sh`.
3. Replace private copies of a struct with one header in `include/game/`, then name its fields.
4. Name the globals (`D_...`).

## Checks before every push

- `python3 tools/verify_changed.py`, then `python3 tools/build.py` (must print OK). build.py alone does not compile the C.
- After changing a header, run `python3 tools/verify_headers.py game/HEADER.h`. It checks every file that includes it, directly or
  through another header.
- A name can change the compiled code: callee names containing stop, exit, abort, error, fatal, fail or alloc are
  treated as cold paths, and "alloc" is not allowed at all. The order of local names can matter too. If a match
  breaks after a rename, pick another name. The operands of `==`, `+` and `&` are ordered by the names of the two variables
  (globals and locals together), so swapping them in the source changes nothing, but renaming one of them does: in
  `Gfx_BindTexture` the local had to become `newBlend` once the global was called `g_CurrentBlend`.
