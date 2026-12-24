#include "game/field_scene.h"
#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/backlog_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/field_status_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_state_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/if_model_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/treasure_funcs.h"
#include "game/camera_globals.h"

extern "C" {

void FieldScene_Unload(FieldScene *fieldScene)
{
    void *e;
    int i;
    Bpt_Disable();
    AreaShape_DeleteAll();
    FieldObj_DeleteAll();
    FieldAsset_Clear();
    DungeonMenu_Unload();
    HuntingHud_Close();
    DungeonDamage_Close();
    TexBank_Free(0x109);
    Backlog_SetCurrentBuffer(0);
    FieldStatus_Exit();
    Treasure_Release();
    FieldTrigger_Reset();
    FieldEffect_Clear();
    IfModel_ReleaseAllPacks();
    Field_ReleaseMapResources();
    BgField_Close();
    FieldAsset_ClearCollisions();
    FieldAsset_DestroyProps();
    Script_Release(&fieldScene->script);
    e = (void *)Event_Get();
    if (e != 0)
        Event_RestoreActors((Event *)e);
    ActorMgr_ClearHiddenRequests();
    ActorMgr_ReleaseActors();
    CharaData_FreeAll();
    CharaPack_ResetAll();
    ScreenFilter_Clear();
    EffectSystem_Close();
    GameState_Set(0);
    GameCamera_Reset((void *)g_Camera);
    fieldScene->flags = 0;
    fieldScene->redEnemyWins = 0;
    fieldScene->battle.battleId = -1;
    fieldScene->battle.flags = 0;
    for (i = 0; i < 4; i++) {
        fieldScene->battle.slotIds[i] = -1;
        fieldScene->battle.paramIds[i] = -1;
        fieldScene->battle.unitParams[i] = 0;
        fieldScene->battle.f38[i] = -1;
        fieldScene->battle.modelVariants[i] = 1;
        fieldScene->battle.costumes[i] = -1;
        fieldScene->battle.paramOffsets[i] = 0;
    }
    fieldScene->battle.battleArea = 0x82;
    fieldScene->battle.turnLimit = 0;
    fieldScene->battle.outcome = 0;
    fieldScene->battle.actionCount = 0;
    fieldScene->battle.perfectFlags = 0;
}
}
