# How the game is put together

What the code shows so far about Fate/Extra CCC's program structure. Function and data names refer to
`symbols/symbol_addrs.txt`; `docs/MODULES.md` gives the address range of each part. Statements marked
*(probable)* rest on one piece of evidence and still need checking.

## Startup and the frame loop

- `Crt_Start` is the module entry: it records the SDK and compiler versions, seeds a value from the
  system timer and thread id, and starts the `user_main` thread at `Crt_UserMain`, which runs
  `Game_Main`.
- `Game_Main` calls `Game_InitSystem` (exit callback, system language, file system, sound, graphics,
  the subsystems' singletons, `srand` from the real-time clock), queues `pack/PRELOAD`
  and waits for it, loads the fonts (`Font_Init`), the initial data (`Game_LoadInitData`,
  `cmn/init.dat`) and the loading screen, then loops: `Game_Frame` (update and draw),
  `Sound_Update(g_Sound)`, `FileTask_Update` (asynchronous file and pak loads), and the kernel
  callbacks.

## Memory

Seven named heaps are created by `Heap_InitAll` and returned by `Heap_Get(i)`: 0 `SOUND`,
1 `NewWork`, 2 `SYSTEM`, 3 `GDATA`, 4 `MASTER`, 5 `SERVANT`, 6 `CRI`. `Mem_New(size)` allocates from
`GDATA` through `Heap_NewOrFail`, which also records the source file and line (a debug allocator kept in the
release build); `Mem_Free` returns memory there. Objects are created with `Mem_New` and destroyed by
deleting destructors (`X_Delete(obj, flags)`: run the destructor, free if `flags & 1`).

## Files and paks

All game data is one archive, `PSP_GAME/INSDIR/GAME.DNS`: a CRI CPK wrapped in Sony's PGD encryption.
`Binder_Init` (`ielib_binder.cpp`) mounts it through CRI File System and registers `Dns_SetKey`, which
hands the 16-byte PGD key to the kernel (`sceIoIoctl` 0x04100001) when CRI opens the file; the English
patch replaces it with `return 0` and ships a decrypted archive. A native port needs the decrypted CPK.

Game data sits in `.pak` archives (sometimes `.cmp`, compressed) loaded in the background. A screen
calls `Pak_Request("pack/<name>")` when it opens and `Pak_Release` when it closes; `FileTask_Update`
advances the queue every frame. `File_Load` loads a single file from the mounted archives
(`ielib_objf.cpp`), `TexBank_Load(path, slot, flags)` puts a `.txb` texture set into a numbered
texture slot if it is not there yet.

## Screens and tasks

Each menu screen is a C++ object driven by a state machine whose states are member-function pointers
(`struct { short delta; short index; void *fn; }`, the cfront layout SNC uses). `Task_SetState`
switches the state function, `Task_SetPhase` sets the step inside a state; each screen's state
constants sit together in the data (for example the equipment menu's at 0x089B4F38). A typical
screen: `X_RequestPack` -> wait for the pak -> `X_LoadAssets` (texture banks, layout `.dat`, motion
`.mob`, message `msg.bin`) -> run -> `X_ReleasePack`.
Scripts open a screen with `X_Open(...)` and then poll `X_IsDone()` each frame until it has closed
(script group 0x30: choices, name entry, command seals, servant select, secrets, progress, poems...).

## 2D layouts

Layout files (`.dat`) are registered by id in `g_LayoutRes` (256 entries): `LayoutRes_Load(path, id,
flag)` loads one unless that id is present, `LayoutRes_Get(id, ...)` returns it, `LayoutRes_Unload(id)`
frees it. Screens use fixed ids (the equipment menu 0x413, day end 0x43D).

Screens are drawn from layouts: a `.dat` layout with named parts (`cursor`, `shar_32x32_00`,
`hp_gage_pc`...) animated by `.mob` motions. A layout object (0x54 bytes: `Layout_Init`,
`Layout_Release`, `Layout_Delete`) wraps a motion instance; `Layout_FindPart(layout, name)` turns a
part name into an index, and most UI code calls the by-name helpers (`Layout_ShowPartNamed`,
position and value setters) hundreds of times. `Layout_PlayMotion` starts one of the layout's motions.

## Text

`Font_Init` loads two glyph textures (`font.txb` in slot 0x20, `ruby.txb` in 0x21) and three glyph
maps: two 16x16 fonts from `kanzi.bin` and a 9x9 ruby (furigana) font from `ruby.bin`. All text goes
through `Text_Parse`, the markup parser shared by `Text_Draw`, `Text_DrawFormatted` and
`Text_Measure`; it expands the player's name placeholders and item references. Dialogue boxes
(`DialogBox_DrawText`), the backlog (`Backlog_Draw`), choices (`Choice_Draw`) and pop-up dialogs are
built on these (the English patch changes their widths and spacing).

The markup uses `#` codes (as the translation tools document them): `#C` + eight digits sets a
colour and `#CDEF` restores the default, `#RUBS`...`#RUBE` wraps ruby text and `#ROFS` offsets it,
`#FAMILY`, `#GIVEN` and `#NICK` insert the player's names, `#SVT` the servant's (optionally with
`[a][b][c]` variants), `#[a][b]#` picks one of two variants by a story flag (`Text_Parse` reads a
flag number and calls `Flag_Get`; in the script this is the player's gender *(probable)*), `#VALnnn` and `#TVALnn` insert values,
`#TITMnnnn` an item name, `#SPnn` special glyphs and `#Tn` a text speed or pause *(probable)*.

## Sound

`g_Sound` is the sound manager. `Sound_PlaySe(snd, bank, ...)` plays a sound effect from one of up
to 0xF1 banks, `Sound_PlayVoice(snd, id, ...)` one of about 13,000 voice clips (the `.at3` names in
the data), `Se_Play(i)` and `Sound_PlaySeIndex(snd, i, ...)` play sound *i* of `g_SeTable` (0x351 entries of
(bank, id, ...) triples; 2 is the cursor sound used by the menus). Banks are `.pbd` files listed in
`g_SoundBankFiles` and loaded on demand (`Sound_LoadBank`, `Sound_FreeBank`).

## Scripts

Story, events and battles are driven by `.dat` bytecode (format decoded by ccc-tl's DatParser). Each
instruction starts with a word whose low byte selects one of 64 opcode groups in `g_ScriptOpGroups`
and whose second byte selects the opcode inside the group's switch. A handler returns 0 to suspend
the script until a later frame. Arguments above 0x7FFFFF00 are references into the script's variable
block (`Script_Arg`). `Script_Update` runs a script and its sub-scripts each frame. A context is 0xE0 bytes
(`Script_Init`); `Script_LoadFile` loads a `.dat` and points the context at its main and exit
entries (the first two words of the file). Groups known from
ccc-tl's decoder: 00 control/timing, 01 flow (if/goto/call/return), 02 memory, 03 compare, 04
variables, 11 sound and voice, 17 save flags, 18 update/render steps, 1F pak loading, 20 render
tasks, 24 render animation, 26 motions, 28 external data, 29 motion controllers, 30 game (choices,
progress, secrets), 35 field, 36 money, 37 events. Groups ccc-tl leaves unnamed are classified by
what their cases call: 13 characters, 15 parameter tables, 16 field scene, 1A field objects, 32 battle.

## Story state

Progress is kept as 8,192 one-bit flags (`g_Flags`, `Flag_Get`/`Flag_Set`, about 190 callers) and an
array of 32-bit variables (`g_Vars`, `Var_Get`/`Var_Set`). Script group 0x17 opcodes 0x64-0x67 read and
write them (ccc-tl: `save.flagSection` and `save.varSection`), so they are part of the save data.

## Tables

`ParamTables_Load` reads `paramData/*.bin` into globals: servant, master and enemy parameters,
servant and enemy attacks, attack data, the player's servant skills, skill data (0x212 entries of 48
bytes, read through `SkillData_GetXX`) and `chaDataTbl.sjis` (five strings per entry, `ChaData_TextN`).
`ItemParam_Load` reads `cmn/item_param_01.bin` (items, 0xE4 bytes each) and `_04.bin` (equipment,
0xB8 bytes); entries start with a (category, id) pair, looked up by `Item_Find`/`Equip_Find`.

## Save data

`SaveData_InitParams` fills the PSP save utility's parameter block (0x600 bytes) for this game
(`NPJH50505`, `SECURE.BIN`); `SaveData_InitExtraParams` builds the same block for `NPJH50247`, the
first Fate/Extra, so the game can read that game's save (carry-over bonuses) *(probable)*.

## Input

`Pad_Init` sets the controller sampling mode, `Pad_Update` reads the buttons once per frame, keeps the
previous state for edge detection and converts the analog stick with a dead zone of 0x30.

## Actors

Characters on the field and in events are actors kept by `g_ActorMgr` in four lists (list heads at
+0x910, 0x1C10 bytes per list; `Actor_FindByKind` walks them). Each frame the script's proc opcodes
(group 0x18) run the steps over all actors: `Proc_UpdateInput`, `Proc_UpdateAnimations`,
`Proc_UpdatePositions`, `Proc_UpdateCollisions`, `Proc_Render3D`. An actor carries its own script
context at +0x100 (its action script, `chrAct.dat` in battle), run by `Actor_UpdateScript`; flag 0x4000
at +0x40 skips an actor. `Actor_FindByName` maps the script names `player`, `master`, `servant` and the
`t`-prefixed variants to actors. An actor's model sits at +0x3F0; its parts are named shapes shown or
hidden with `Model_ShowShape` (`weapon_0NShape`, `cheekShape`, `glassShape`, `hair_aShape`,
the hand shapes), which is how expressions, glasses, weapons and hand poses change.

## Dungeon objects

Objects placed on a field are kept in four lists (`g_FieldObjLists`, one list per area slot, heads at
+0x230 of each). An object's type is its name at +0x120: `FieldObj_IsTreasure`, `_IsRareTreasure`,
`_IsStairs`, `_IsCheckpoint`, `_IsRecovery`, `_IsSwitch`, `_IsWall`, `_IsBarrier`, `_IsEnemyFlag` compare
it. The `FieldObj_Toggle*` functions walk all lists and switch flag 0x20 on every object with a given
name and id (chocolate walls, the three shield levels, Rani's and Jinako's doors), then store the new
state in a story flag: `Flag_SetObject(id, on)` uses flag 0x14B7 + id, `Flag_SetFloorObject` a range
that depends on the current floor, so opened doors stay open after saving.

## Battle

`Battle_Enter` (found through the English patch's hook for entering battle mode) loads the battle
camera script `battle/Script/camSp.dat` and the battle sequence script `battleSeq.dat` into a script
context of the battle object (+0xE0) and runs it once, then creates the battle HUD (0xAF0 bytes,
`BattleHud_Init`). `Battle_Exit` tears it down. The battle itself is therefore script-driven: each
character's `chrAct.dat` runs in its actor's script context, and the HUD functions around
0x08858000 show and hide the parts named `damage_pc`, `log_pc_bg`, `cmd_pc_00`, `hp_gage_pc`...

## Still unknown

- Battle rules: how commands are chosen and resolved, damage formulas, AI. The tables are named
  (`g_SkillDataTbl` and the other `paramData` tables) but not their fields.
- The 3D side: model, animation and effect formats (`.Im`, `.mob`, `.IMM`/`.ANM`/`.IMTA`, `.efp`/`.efc`)
  and the field renderer.
- Most opcode groups of the script VM (0x05, 0x0C-0x10, 0x12-0x16, 0x19-0x1E, 0x21-0x25, 0x31-0x33);
  ccc-tl's decoder knows their operand layouts but not their meaning.
- The per-screen state functions beyond loading and opening: what each state of a menu does.
