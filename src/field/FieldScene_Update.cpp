#include "game/field_scene.h"
#include "game/pad.h"
#include "game/save.h"
#include "game/script.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/backlog_funcs.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/field_status_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/script_funcs.h"
#include "game/select_funcs.h"
#include "game/story_flags.h"

static inline bool PadPressed(int index)
{
    return g_Pad.btn[index].pressed == 0;
}

static inline bool HasFlag80(FieldScene *field)
{
    return (field->flags & 0x80) != 0;
}

extern "C" {
void FieldScene_Update(Field *fieldArg)
{
    FieldScene *field = (FieldScene *)fieldArg;
    switch (field->state) {
    case 0:
        break;
    case 1: {
        int nextState = 3;
        if (Field_RequestResidentPak(field->areaId))
            nextState = 2;
        field->state = nextState;
        break;
    }
    case 2:
        if (Field_IsResidentPakReady()) {
            Field_LoadResident();
            field->state = 3;
        }
        break;
    case 3: {
        int nextState = 5;
        if (Field_RequestLevelPak(field->areaId))
            nextState = 4;
        field->state = nextState;
        break;
    }
    case 4:
        if (Field_IsLevelPakReady()) {
            Field_LoadLevelData();
            field->state = 5;
        }
        break;
    case 5:
        BgField_RequestMapPak(field->areaId);
        Field_RequestSubMapPak(field->areaId, -1, -1);
        field->state = 6;
        break;
    case 6:
        if (Field_IsMapPakReady() && Field_IsSubMapPakReady()) {
            FieldScene_Load((Scene *)field, field->areaId);
            field->state = 7;
        }
        break;
    case 7:
        BgField_UpdateCurrent();
        FieldEffect_RemoveFinished();
        if (!Event_IsActive()) {
            if (ScreenFx_IsFadeDone() && ScreenFx_IsFieldFadeDone() && g_GameState.pauseMode == 0 && !Event_Get()) {
                Field_UpdateObjectiveTimer();
                if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(8)) {
                    if (!(field->flags & 1))
                        return;
                    if (!(g_GameState.flags & 0x4000)) {
                        Actor *actor = Actor_FindByKind(0);
                        if (actor && !(actor->stateFlags & 2)) {
                            if (Flag_Get(0x1E)) {
                                Field_HideObjective();
                                SaveMenu_Open(4, -1, -1);
                            } else if (!Flag_Get(FLAG_MAIN_MENU_LOCKED)) {
                                Field_HideObjective();
                                MainMenu_RequestEquip((MainMenu *)MainMenu_GetInstance());
                                GameState_Set(1);
                            }
                        }
                    }
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(11)) {
                    if (!(field->flags & 1))
                        return;
                    if (g_GameState.flags & GAME_DUNGEON) {
                        if (!Flag_Get(FLAG_DUNGEON_MENU_LOCKED)) {
                            Field_HideObjective();
                            if (!(g_GameState.flags & 0x8000)) {
                                Actor *actor = Actor_FindByKind(0);
                                if (actor && !(actor->stateFlags & 2) && DungeonMenu_Show())
                                    GameState_Set(1);
                            }
                        }
                    } else if (!Flag_Get(FLAG_SELECT_LOCKED)) {
                        Field_HideObjective();
                        if (Select_Show())
                            GameState_Set(1);
                    }
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(1)) {
                    if (!(field->flags & 1))
                        return;
                    Field_ShowObjective();
                }
            }
        } else {
            if (g_GameState.pauseMode)
                return;
            if (PadPressed(11) & !HasFlag80(field)) {
                unsigned int flags = g_GameState.flags;
                if (!(flags & 0x100000) && !(flags & 0x40200))
                    Backlog_OpenCurrent();
            }
        }
        {
            unsigned int flags = g_GameState.flags;
            if (flags & 4) {
                int deleteFlags;
                g_GameState.pauseMode = 0;
                g_GameState.flags = flags & ~4;
                deleteFlags = 0;
                if (field->enemyKind == 2 || field->enemyKind == 3)
                    deleteFlags = 0x20000000;
                FieldObj_DeleteByFlags(deleteFlags);
                DungeonHud_ClearLog();
                DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
                Battle_New(&field->battle);
                FieldScene_SetEnabled(field, 0, 1);
                return;
            }
            if (!(field->flags & 0x80) && !(flags & 0x20000000)) {
                FieldScene_UpdatePadToggle((Field *)field);
                if (!Event_Get()) {
                    if (g_GameState.pauseMode == 0)
                        Script_Update(&field->script, 0);
                    RenderTask_UpdateAll((MobLayout *)&field->script);
                }
            }
        }
        MainMenu_UpdateDigits((unsigned char *)MainMenu_GetInstance());
        if (g_GameState.pauseMode == 0 && !Event_IsActive())
            FieldStatus_Update();
        break;
    case 8:
        if (!Event_Get()) {
            FieldScene_Unload(field);
            Field_ReleaseSubMapPak();
            BgField_ReleaseMapPak();
            field->state = 9;
        }
        break;
    case 9:
        Field_ReleaseLevelIfChanged();
        field->state = 10;
        break;
    case 10:
        Field_ReleaseResidentIfChanged();
        field->state = 1;
        break;
    case 11:
    case 12:
        break;
    case 13:
        BgField_UpdateCurrent();
        if (ScreenFx_IsFieldFadeDone()) {
            field->state = 8;
            field->fadeOutFrames = 0;
        }
        break;
    }
    if (Event_Get())
        Event_Update((Event *)Event_Get());
}
}
