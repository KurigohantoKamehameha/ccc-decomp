#include "game/funcs.h"
#include "game/protos.h"
#include "game/field_scene.h"
extern int g_Camera;
void Bpt_Disable(void);
void AreaShape_DeleteAll(void);
void FieldObj_DeleteAll(void);
void FieldAsset_Clear(void);
void DungeonMenu_Unload(void);
void HuntingHud_Close(void);
void DungeonDamage_Close(void);
void Backlog_SetCurrentBuffer(int a);
void FieldStatus_Exit(void);
void Treasure_Release(void);
void FieldTrigger_Reset(void);
void FieldEffect_Clear(void);
void IfModel_ReleaseAllPacks(void);
void Field_ReleaseMapResources(void);
void BgField_Close(void);
void FieldAsset_ClearCollisions(void);
void FieldAsset_DestroyProps(void);
void Script_Release(void *p);
void Event_RestoreActors(void *e);
void ActorMgr_ClearHiddenRequests(void);
void ActorMgr_ReleaseActors(void);
void CharaData_FreeAll(void);
void CharaPack_ResetAll(void);
void ScreenFilter_Clear(void);
void EffectSystem_Close(void);
void GameCamera_Reset(int a);
void FieldScene_Unload(FieldScene *m)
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
    Script_Release(((char *)&m->script));
    e = Event_Get();
    if (e != 0)
        Event_RestoreActors(e);
    ActorMgr_ClearHiddenRequests();
    ActorMgr_ReleaseActors();
    CharaData_FreeAll();
    CharaPack_ResetAll();
    ScreenFilter_Clear();
    EffectSystem_Close();
    GameState_Set(0);
    GameCamera_Reset(g_Camera);
    m->flags = 0;
    m->redEnemyWins = 0;
    m->battle.battleId = -1;
    m->battle.flags = 0;
    for (i = 0; i < 4; i++) {
        m->battle.slotIds[i] = -1;
        m->battle.paramIds[i] = -1;
        m->battle.unitParams[i] = 0;
        m->battle.f38[i] = -1;
        m->battle.modelVariants[i] = 1;
        m->battle.costumes[i] = -1;
        m->battle.paramOffsets[i] = 0;
    }
    m->battle.battleArea = 0x82;
    m->battle.turnLimit = 0;
    m->battle.outcome = 0;
    m->battle.actionCount = 0;
    m->battle.perfectFlags = 0;
}
