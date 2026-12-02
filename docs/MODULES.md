# Module map of FATE_MAIN

The linker kept the game's object files in order, so each subsystem is one contiguous address range.
The ranges below come from the data paths, asset names and source-file paths that each function
references (`tools/modules.py` collects that evidence into `symbols/modules.tsv`), and from the names
given so far. Boundaries are approximate to a few functions where no evidence sits right at the edge.

## Game code

| Range | Module | Evidence |
|---|---|---|
| 08804000-08820C00 | Characters and models | `pack/chara_pack_*`, `chr/<name>/*.mob` and `.Im`, body-part shapes (`R_hand_*Shape`, `weapon_0*Shape`, `hair_*Shape`), default player names (岸波 白野, ザビ子) |
| 08820C00-088239D0 | Character table | `cmn/chr_tbl.dat`, roles `player`/`master`/`servant` |
| 088239D0-08838D00 | Parameter tables and battle rules (probable) | `paramData/ServentParamTbl.bin`, `MasterParamTbl`, `EnemyParamTbl`, `AtkDataTbl`, `EnemyAtkTbl`, `MySvtSkillTbl` |
| 08838D00-08858000 | Battle | skill names, `effect/battle/*.efp`, `battle/Script/battleSeq.dat`, `camSp.dat`, per-character `chrAct.dat`, Noble Phantasm (`hougu`) assets |
| 08858000-08861000 | Battle HUD | `damage_pc`, `log_pc_bg`, `cmd_pc_00`, `hp_gage_pc`, `mp_gage_pc`, `bst_icon`, `battle/interface/result_*` |
| 08871600-088B6300 | Menu screens, one file each, roughly alphabetical | advice, bbc, chara, deadend, dialog, equip (`0887555C`), event, gallery, gameover, ifmodel, infomatrixex, infomatpop, item, logo, mainmenu, mission, modeselect, nameentry, option, progress, osioki, reizyu, save, sg, sg_dir, svtselect, shop, staffroll, status, title, tutorial |
| 088B6300-088BD700 | 2D layout framework | `Layout_FindPart` and the part setters (300+ callers each), `Text_Measure` |
| 088BD700-088D5C00 | Dungeon UI | arearoute, dungeon menu and HUD (`interface/dungeon/*`, minimap), dayend, dayresult, hunting, triggerget/triggeruse, beginning, dungeonselect, move/select, myroom, poem |
| 088D5C00-088DB200 | Events | `event/%s.bin`, event character packs `ev_d_*` |
| 088DB200-088E0000 | Field gimmicks | doors, switches, treasure, checkpoints, recovery points, walls, enemy flags |
| 088E0000-08919000 | IePSPlib engine | heaps (`IePSPAllocMng.cpp`), fonts and text, `ie2d_prim_filter_psp.cpp`, texture banks (`ie2d_texbnk_psp.cpp`), camera, 3D model and shadow (`IePSPModel.cpp`, `ie3d_shadow.cpp`), archive binder (`ielib_binder.cpp`), compressed data (`ielib_cmpd.cpp`), file objects and pak tasks (`ielib_objf.cpp`, `ielib_objftask.cpp`), `IePSPFile.cpp`, sound threads, save data, display/read threads |
| 0891A000-0893AE00 | Script VM opcode handlers | `g_ScriptOpGroups`, `ScriptOp_*` |
| 0893AE00-08959000 | VM helpers, dialog box, 3D assets, backlog | `Script_*`, dialog text box, `.IMM`/`.ANM`/`.IMTA` loaders, backlog text |
| 08959000-0896A000 | Field and dungeon runtime | `field_new/*`, `pack/field_map_*`, `dungeon_level_*`, `school_area_*`, residents |
| 0896A000-0896DDD4 | Game flow and entry | gameover, movies, `main.cpp`, `pack/PRELOAD`, encounters, status effects (`STAN`, `POISON`), `user_main`, C runtime |
| 0899EFF8-089A67AC | SNC template and inline instances | list helpers, state machine (`Task_*`), placed after the libraries |

## Libraries

| Range | Library |
|---|---|
| 0896DDD4-0898609C | CRI File System |
| 0898609C-08996000 | libc, libm, libgcc soft-float |
| 08996000-08999000 | libgu |
| 08999000-0899EFF8 | libsas wrappers, VFPU math, other SDK code |
| 089A67AC- | import stubs |
