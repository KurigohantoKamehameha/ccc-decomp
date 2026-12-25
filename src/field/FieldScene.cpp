#include "game/field_scene.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/backlog_funcs.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/choice_funcs.h"
#include "game/dialog_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/event_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"
#include "game/field_status_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_state_funcs.h"
#include "game/hunting_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/if_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/path_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_state.h"
#include "game/script_task_funcs.h"
#include "game/select_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/stl.h"
#include "game/story_flags.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/task_internal.h"
#include "game/tex_bank_funcs.h"
#include "game/treasure_funcs.h"
#include "game/ui_funcs.h"
#include "game/vec.h"

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern char s_shab_pay_01[1], s_E_RED_01[1], s_E_RED_02[1];
}

void FieldScene_DestroyStub(void)
{
}

bool FieldScene_Create(unsigned char skipNext)
{
    if (!g_FieldScene) {
        FieldScene *scene = 0;
        FieldScene *p = (FieldScene *)Mem_New(0x210);
        if (p) {
            FieldScene_Ctor(p, skipNext);
            scene = p;
        }
        g_FieldScene = scene;
        FieldScene_Init((Task *)g_FieldScene);
        Field_SetSkipNext(skipNext);
    }
    return g_FieldScene != 0;
}

void FieldScene_Destroy(void)
{
    if (g_FieldScene) {
        FieldScene_Unload(g_FieldScene);
        if (g_FieldScene->screenTask)
            ScriptTask_Release((ScriptTask *)g_FieldScene->screenTask);
        g_FieldScene->done = 1;
        g_FieldScene = 0;
        Chara_ReleaseCommon();
        Backlog_Destroy();
        Dialog_Destroy();
        Event_CloseCurrent();
        Field_ReleaseLevel();
        Field_ReleaseResident();
        BgField_Destroy();
        Select_Close();
        Choice_Close();
        FieldAsset_Clear();
        Bpt_Delete();
        FieldScene_DestroyStub();
    }
}

void FieldScene_OpenCurrent(void)
{
    if (g_FieldScene)
        FieldScene_Open((FieldScene *)g_FieldScene);
}

int FieldScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        return FieldScene_IsOpen(g_FieldScene);
    return 0;
}

void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        FieldScene_Close((int)g_FieldScene);
}

int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = FieldScene_IsClosed((int)g_FieldScene);
    return r0;
}

void FieldScene_Draw(int fieldScene)
{
    int state;
    int new_var;
    unsigned int mainMenu;
    if (CharaRes_AllReady()) {
        if (!Event_Get()) {
            RenderTask_DrawAll((int)&((FieldScene *)fieldScene)->script);
            state = ((FieldScene *)fieldScene)->state;
        } else {
            mainMenu = Event_Get();
            Event_Draw(mainMenu);
            state = ((FieldScene *)fieldScene)->state;
        }
        new_var = state;
        if (new_var < 8) {
            if (state < 7) {
                return;
            }
        } else if (new_var != 0xD) {
            return;
        }
        BgField_DrawCurrent();
        mainMenu = (unsigned int)MainMenu_GetInstance();
        MainMenu_Draw((MainMenuView *)mainMenu);
    }
}

void FieldScene_Unload(FieldScene *fieldScene)
{
    void *event;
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
    event = (void *)Event_Get();
    if (event != 0)
        Event_RestoreActors((Event *)event);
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

unsigned int *FieldScene_GetPoint(int fieldScene, int index, unsigned int *out)
{
    unsigned int *entry;
    unsigned int offset;
    int *table;
    table = (int *)((FieldScene *)fieldScene)->pointTable;
    if (!table || *table <= index) {
        return 0;
    }
    offset = table[index + 1];
    entry = (unsigned int *)(((FieldScene *)fieldScene)->script.base + offset);
    *out = *entry;
    return entry + 1;
}

typedef struct FieldPointNames {
    int count;
    int offsets[1];
} FieldPointNames;

int FieldScene_FindPoint(FieldScene *fieldScene, char *name)
{
    FieldPointNames *names = (FieldPointNames *)fieldScene->pointNames;
    int i, count;
    if (!names)
        return 0;
    count = names->count;
    for (i = 0; i < count; i++) {
        int offset = names->offsets[i];
        if (strcmp(name, fieldScene->script.base + offset) == 0)
            return i;
    }
    return -1;
}

void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param)
{
    scene->battle = *param;
}

void FieldScene_ResetCamera(FieldScene *fieldScene)
{
    Vec3WA rot;
    void *actor;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (g_GameState.flags & GAME_DUNGEON) {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->dungeonDistance;
        g_Camera->eyeHeight = g_CameraParams->dungeonEyeHeight;
        g_Camera->targetHeight = g_CameraParams->dungeonTargetHeight;
        GameCamera_SetFov(g_Camera, g_CameraParams->dungeonFov * 0.017453292f);
    } else {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->fieldDistance;
        g_Camera->eyeHeight = g_CameraParams->fieldEyeHeight;
        g_Camera->targetHeight = g_CameraParams->fieldTargetHeight;
        GameCamera_SetFov(g_Camera, g_CameraParams->fieldFov * 0.017453292f);
    }
    g_Camera->actorKind = 0;
    g_Camera->flags |= 0x20;
    g_Camera->yawMin = 0.0f;
    g_Camera->yawMax = 360.0f;
    g_Camera->flags |= 0x20;
    actor = Actor_FindByKind(0);
    if (actor) {
        rot.y = Actor_GetYaw((Actor *)actor) + 3.1415927f;
    }
    g_Camera->angles = rot;
    GameCamera_SetRoll(g_Camera, 0.0f);
    g_Camera->flags = 2;
    ((int *)fieldScene)[0x6C / 4] = 0;
}

void FieldScene_UpdatePadToggle(Field *fieldScene)
{
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[1].pressed == 0) & 0xFF) {
            ((FieldScene *)fieldScene)->padToggle = (((FieldScene *)fieldScene)->padToggle == 0);
        }
    } else {
        FieldScene_ClearPadToggle((FieldScene *)fieldScene);
    }
}

void FieldScene_ClearPadToggle(FieldScene *fieldScene)
{
    fieldScene->padToggle = 0;
}

void FieldScene_StartFadeIn(FieldScene *fieldScene)
{
    int frames = fieldScene->fadeInFrames;
    if (frames > 0) {
        if (!fieldScene->whiteFade) {
            ScreenFx_StartFieldFade(0xFF000000, 0, frames);
            return;
            return;
        }
        ScreenFx_StartFieldFade(0xFFFFFFFF, 0xFFFFFF, frames);
    }
}

void FieldScene_ClearFade(FieldScene *fieldScene)
{
    fieldScene->fadeInFrames = 0;
    fieldScene->fadeOutFrames = 0;
    fieldScene->whiteFade = 0;
}

int FieldScene_UpdateFade(FieldScene *fieldScene)
{
    if (fieldScene->fadeInFrames <= 0)
        return 1;
    if (ScreenFx_IsFieldFadeDone()) {
        fieldScene->fadeInFrames = 0;
        fieldScene->fadeOutFrames = 0;
        fieldScene->whiteFade = 0;
        return 1;
    }
    return 0;
}

int FieldScene_HasNoFade(FieldScene *fieldScene)
{
    return (fieldScene->fadeOutFrames < 1);
}

void FieldScene_RunSubScript(FieldScene *fieldScene)
{
    if (!(fieldScene->subScript == -1)) {
        Script_PrepareSub(&fieldScene->script, fieldScene->subScript);
        Script_RunAt(&fieldScene->script, fieldScene->script.pc);
    }
}

FieldScene *FieldScene_Ctor(FieldScene *fieldScene, unsigned char skipNext)
{
    int i;
    Task_Ctor((Task *)fieldScene, 0);
    fieldScene->vtable = FieldScene_vtable;
    fieldScene->flags = 0;
    fieldScene->state = 0;
    fieldScene->areaId = -1;
    fieldScene->pointTable = 0;
    fieldScene->pointNames = 0;
    fieldScene->scriptTable = 0;
    fieldScene->subScript = -1;
    fieldScene->redEnemyWins = 0;
    fieldScene->screenTask = 0;
    Script_Init(&fieldScene->script);
    fieldScene->battle.outcome = 0;
    fieldScene->battle.actionCount = 0;
    fieldScene->battle.perfectFlags = 0;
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
    fieldScene->f1EC = 0;
    fieldScene->skipNext = skipNext;
    fieldScene->padToggle = 0;
    fieldScene->fadeOutFrames = 0;
    fieldScene->fadeInFrames = 0;
    fieldScene->whiteFade = 0;
    fieldScene->scriptFlag = 0;
    return fieldScene;
}

void FieldScene_Dtor(FieldScene *fieldScene, int flags)
{
    if (fieldScene) {
        fieldScene->vtable = (void *)FieldScene_vtable;
        Script_Dtor(&fieldScene->script, 2);
        Task_Dtor((Task *)fieldScene, 0);
        if (flags & 1)
            Mem_Free(fieldScene);
    }
}

int FieldScene_IsOpen(void *arg0)
{
    return 1;
}

void FieldScene_Close(int fieldScene)
{
    FieldScene_Destroy();
}

int FieldScene_IsClosed(int arg0)
{
    return 1;
}

static inline bool PadPressed(int index)
{
    return g_Pad.btn[index].pressed == 0;
}

static inline bool HasFlag80(FieldScene *field)
{
    return (field->flags & 0x80) != 0;
}

void FieldScene_Init(Task *task)
{
    Choice_Open();
    Select_Open();
    Bpt_Create();
    ((FieldScene *)task)->pointTable = 0;
    ((FieldScene *)task)->pointNames = 0;
    BgField_Create();
    FieldTrigger_Init();
    FieldAsset_InitCollisions();
    FieldAsset_DestroyProps();
    Treasure_Init();
    Dialog_Create();
    Backlog_Create();
    ScreenFx_Reset();
    Chara_InitCommon();
    for (int i = 0; i < (int)task->children.size(); i++)
        Task_SetEnabled((Task *)Task_GetChild(task, i), 0);
    ((FieldScene *)task)->f1EC = 0;
    Task_AddChild((Task *)g_RootTask, task);
    Task_SetPriority(task, 3);
}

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

void FieldScene_StartBattle(FieldScene *fieldScene, Actor *player, Actor *enemy, int flags, int isEvent, float arg5)
{
    if (fieldScene->flags & 0x400) {
        return;
    }
    Sound_StopStream((Sound *)g_Sound);
    ActorMgr_DeleteStepEffects();
    if (enemy->fx) {
        FieldEffect_Delete((int)enemy->fx);
        enemy->fx = 0;
    }
    fieldScene->battle.flags &= ~0x4200;
    fieldScene->battle.turnLimit = 0;
    fieldScene->battle.flags = flags | fieldScene->battle.flags;
    g_GameState.flags &= ~(GAME_BATTLE_PENDING | GAME_BATTLE_FADE);
    fieldScene->battle.flags &= ~0x30000;
    if (!isEvent) {
        g_GameState.flags |= GAME_BATTLE_PENDING;
        fieldScene->battle.flags |= 0x10000;
    } else {
        g_GameState.flags |= GAME_BATTLE_FADE;
        fieldScene->battle.flags |= 0x20000;
    }
    FieldScene_ClearPadToggle(fieldScene);
    if (enemy->safeTime) {
        if ((*(int *)&enemy->reactions) & 0x40) {
            fieldScene->battle.flags |= 0x4000;
        } else {
            fieldScene->battle.flags |= 0x200;
        }
    }
    fieldScene->battle.battleId = -1;
    if (player->partner) {
        fieldScene->battle.unitParams[0] = (*(int *)&player->partner->data);
        fieldScene->battle.paramIds[0] = player->partner->charaId;
        fieldScene->battle.modelVariants[0] = player->partner->modelVariant;
        fieldScene->battle.costumes[0] = player->partner->variant;
        fieldScene->battle.slotIds[0] = player->partner->id;
    }
    if (enemy->partner) {
        fieldScene->battle.unitParams[1] = (*(int *)&enemy->partner->data);
        fieldScene->battle.paramIds[1] = enemy->partner->charaId;
        fieldScene->battle.modelVariants[1] = enemy->partner->modelVariant;
        fieldScene->battle.costumes[1] = enemy->partner->variant;
    } else {
        fieldScene->battle.unitParams[1] = (*(int *)&enemy->data);
        fieldScene->battle.modelVariants[1] = enemy->modelVariant;
        fieldScene->battle.costumes[1] = enemy->variant;
        if (enemy->battleEnemyId != -1) {
            int r = CharaParam_FindIndex(enemy->battleEnemyId);
            enemy->charaId = r;
            Chara_InitParams(enemy, 1, 0, 0);
            int m = (*(int *)&enemy->data);
            fieldScene->battle.paramIds[1] = r;
            fieldScene->battle.unitParams[1] = m;
            fieldScene->battle.slotIds[1] = enemy->battleEnemyId;
        } else {
            fieldScene->battle.paramIds[1] = enemy->charaId;
            fieldScene->battle.slotIds[1] = enemy->id;
        }
    }
    if (player->leader) {
        fieldScene->battle.unitParams[2] = (*(int *)&player->leader->data);
        fieldScene->battle.paramIds[2] = player->leader->charaId;
        fieldScene->battle.modelVariants[2] = player->leader->modelVariant;
        fieldScene->battle.costumes[2] = player->leader->variant;
    } else if (player->partner) {
        fieldScene->battle.unitParams[2] = (*(int *)&player->data);
        fieldScene->battle.paramIds[2] = player->charaId;
        fieldScene->battle.modelVariants[2] = player->modelVariant;
        fieldScene->battle.costumes[2] = player->variant;
    } else {
        fieldScene->battle.unitParams[2] = 0;
        fieldScene->battle.paramIds[2] = -1;
        fieldScene->battle.modelVariants[2] = 1;
        fieldScene->battle.costumes[2] = -1;
    }
    if (enemy->leader) {
        fieldScene->battle.unitParams[3] = (*(int *)&enemy->leader->data);
        fieldScene->battle.paramIds[3] = enemy->leader->charaId;
        fieldScene->battle.modelVariants[3] = enemy->leader->modelVariant;
        fieldScene->battle.costumes[3] = enemy->leader->variant;
    } else if (enemy->partner) {
        fieldScene->battle.unitParams[3] = (*(int *)&enemy->data);
        fieldScene->battle.paramIds[3] = enemy->charaId;
        fieldScene->battle.modelVariants[3] = enemy->modelVariant;
        fieldScene->battle.costumes[3] = enemy->variant;
    } else {
        fieldScene->battle.unitParams[3] = 0;
        fieldScene->battle.paramIds[3] = -1;
        fieldScene->battle.modelVariants[3] = 1;
        fieldScene->battle.costumes[3] = -1;
    }
    if (isEvent) {
        void *event = (void *)(Event_Get());
        if (event) {
            Event_ReleaseRes((Event *)event);
        }
    }
    fieldScene->battle.battleId = -1;
    fieldScene->enemyRank = EnemyId_GetRank(enemy->charaId, enemy->id);
    fieldScene->enemyKind = enemy->kind;
    if (player->kind == 0 || player->kind == 1) {
        g_Save.battleCount++;
        g_Save.battleCount = g_Save.battleCount > 999999 ? 999999 : g_Save.battleCount;
    }
}

int FieldScene_GetAreaId(FieldScene *fieldScene)
{
    return fieldScene->areaId;
}

unsigned int FieldScene_RunScript(FieldScene *scene, int scriptId)
{
    if (scene->scriptTable && scene->script.owner) {
        Script *script = &scene->script;
        int *offset = &((int *)scene->scriptTable)[scriptId];
        Script_RunAt(script, (int *)(scene->script.base + *offset));
    }
    return 1;
}

struct T {
    char pad[0x140];

    T(int a, int b, int c) { ScriptTask_Ctor((ScriptTask *)this, a, b, c); }

    static void *operator new(unsigned int n) { return Mem_New(n); }
};

void FieldScene_Open(FieldScene *fieldScene)
{
    g_GameState.startArea = g_GameState.nextArea != -1 ? g_GameState.nextArea : 0x47;
    T *screenTask = new T(0x20, 1, 1);
    fieldScene->screenTask = screenTask;
    if (screenTask)
        ScriptTask_LoadFile((ScriptTask *)screenTask, "field_new/main/0000.dat");
}

typedef unsigned int u32;

typedef struct Node {
    struct Node *next;
    int f4;
    void *obj;
} Node;

struct Iter {
    Node *n;

    Iter() : n(0) {}

    Iter(Node *p) : n(p) {}

    Node *operator->() const { return n; }

    Iter &operator++()
    {
        n = n->next;
        return *this;
    }

    bool operator!=(const Iter &b) const { return n != b.n; }
};

void FieldScene_SetEnabled(FieldScene *fieldScene, unsigned char enabled, int skip)
{
    Task_SetEnabled((Task *)fieldScene, enabled);
    Iter it;
    for (it = Iter(((Node *)fieldScene->children)->next); it != Iter(((Node *)fieldScene->children)); ++it) {
        if (it->obj)
            Task_SetEnabled((Task *)it->obj, enabled);
    }
    Chara_SetTaskEnabled(enabled);
    ScreenFx_SaveOrRestore(enabled);
    if (skip) {
        if (enabled == 0) {
            GameState *gameState = &g_GameState;
            (*(u32 *)&gameState->flags) &= ~0x10;
            (*(u32 *)&gameState->flags) |= 8;
            Event_SetActive(1);
            if ((*(u32 *)&gameState->flags) & 0x2000)
                ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        return;
    }
    if (enabled == 0) {
        (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_ACTIVE;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_SUSPENDED;
        Event_SetActive(1);
        if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE)
            ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        return;
    }
    {
        Actor *player = Actor_FindByKind(0);
        if (player) {
            int anim = 0;
            if (fieldScene->battle.outcome == 1) {
                if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
                    if (g_Save.servantHp <= 0)
                        g_Save.servantHp = 1;
                } else {
                    player->blinkTime = 150;
                    anim = 0x11;
                    FieldStatus_Remove(3);
                }
            } else if (fieldScene->battle.outcome == 2) {
                Actor *actor;
                player->blinkTime = 150;
                if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                    player->aiEvents |= 0x40000000;
                actor = Actor_FindByKind(fieldScene->enemyKind);
                if (actor) {
                    actor->blinkTime = 150;
                    Actor_ResetAiDash(actor);
                }
            } else {
                int kind = fieldScene->enemyKind;
                if (kind != 2 && kind != 3) {
                    Actor *actor = Actor_FindByKind(kind);
                    if (actor) {
                        Actor *target;
                        int hit;
                        player->autoWinCount++;
                        if (!player->partner)
                            target = player;
                        else
                            target = player->partner;
                        hit = 0;
                        if (strcmp(actor->name, s_shab_pay_01) == 0) {
                            player->aiEvents |= 0x10000000;
                            hit = 1;
                        } else if (strcmp(actor->name, s_E_RED_01) == 0) {
                            fieldScene->redEnemyWins++;
                            player->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(actor->name, s_E_RED_02) == 0) {
                            fieldScene->redEnemyWins++;
                            player->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(actor->name, "E_RED_03") == 0) {
                            fieldScene->redEnemyWins++;
                            player->aiEvents |= 0x20000000;
                            hit = 1;
                        }
                        if (!hit) {
                            if (fieldScene->battle.flags & 0x8000) {
                                fieldScene->battle.flags &= ~0x8000;
                                player->aiEvents |= 0x4000000;
                            } else {
                                if (!Actor_CompareLevel(target, actor))
                                    player->aiEvents |= 4;
                                else
                                    player->aiEvents |= 1;
                            }
                            if (fieldScene->battle.flags & 0x200000) {
                                fieldScene->battle.flags &= ~0x200000;
                                player->aiEvents |= 0x8000000;
                            }
                        }
                    }
                } else {
                    player->aiEvents |= 0x10;
                }
            }
            player->flags |= 2;
            player->primaryAction = anim;
            player->footprintDelay = 4;
            if (player->partner) {
                player->partner->flags |= 2;
                player->partner->primaryAction = anim;
                player->partner->footprintDelay = 4;
            }
            player->autoBattleTimer += 3;
        }
    }
    {
        int kind = fieldScene->enemyKind;
        if (kind == 2 || kind == 3) {
            int anim = 0;
            int blinkTime = 0;
            Actor *actor = Actor_FindByKind(2);
            if (actor) {
                if (!fieldScene->battle.outcome) {
                    anim = 0x11;
                    if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                        blinkTime = 150;
                } else {
                    actor->aiEvents |= 0x10;
                }
                if (blinkTime)
                    actor->blinkTime = blinkTime;
                actor->flags |= 2;
                actor->primaryAction = anim;
                if (actor->partner) {
                    if (blinkTime)
                        actor->partner->blinkTime = blinkTime;
                    actor->partner->flags |= 2;
                    actor->partner->primaryAction = anim;
                }
            }
        } else {
            Actor *actor = Actor_FindByKind(kind);
            if (actor) {
                if (fieldScene->battle.outcome)
                    actor->safeTime = 0;
                if (!(actor->flags & 0x20000000) && !fieldScene->battle.outcome) {
                    int id;
                    if (actor->assetFlags & 1) {
                        actor->stateFlags |= 0x200;
                        Actor_SetAction(actor, 0x17, 0);
                    } else {
                        actor->flags |= 0x80;
                        Actor_SetAction(actor, ACTION_DEFEATED, 0);
                    }
                    id = fieldScene->enemyRank;
                    if (id != EnemyId_GetRank(actor->charaId, actor->id)) {
                        Actor *actor = Actor_FindByKind(0);
                        if (actor)
                            actor->aiEvents |= 0x4000;
                    }
                }
            }
        }
    }
    (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_SUSPENDED;
    (*(u32 *)&g_GameState.flags) &= ~GAME_BATTLE_PENDING;
    if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
        int event;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_ACTIVE;
        event = Event_Get();
        if (event) {
            Event_StartLoad((Event *)event);
            ScreenFx_StartFade(0xFF000000, 0xFF000000, 1, 0);
        }
    } else {
        (*(u32 *)&g_GameState.flags) |= 0x30;
    }
    if (g_Camera) {
        g_Camera->flags |= 2;
        GameCamera_SetRoll(g_Camera, 0.0f);
        GameCamera_SetFov(g_Camera, 0.7853982f);
        g_Camera->flags |= 0x10;
        g_Camera->approachFrames = 5;
        g_Camera->prevMode = g_Camera->mode;
        g_Camera->mode = 1;
        GameCamera_HaltShake(g_Camera);
    }
    ActorMgr_ExpireTimers();
    if (!FieldTrap_IsPoisonOn())
        FieldStatus_Remove(3);
    if (!FieldTrap_IsZoneOn()) {
        int bgField = BgField_Get();
        if (bgField)
            BgField_DeleteGroundEffect((BgField *)bgField);
    }
}

struct Scene : FieldScene {};

void FieldScene_Load(Scene *scene, int id)
{
    char scriptPath[0x100];
    char dirPath[0x100];
    char tempPath[0x100];
    char areaStr[0x10];
    int i;
    scene->flags = 0;
    scene->pointTable = 0;
    scene->pointNames = 0;
    EffectSystem_Open();
    sprintf(scriptPath, "field_new/%03d/0000.dat", id);
    Path_GetDir(scriptPath, tempPath);
    Path_GetFileName(tempPath, areaStr);
    g_GameState.area = atoi(areaStr);
    g_GameState.f20 = 0;
    g_GameState.fieldId = id;
    g_Save.checkpointArea = id;
    GameState_Set(0);
    ((int *)&g_GameState.screenParams)[0] = 0;
    ((int *)&g_GameState.screenParams)[1] = 0xA4;
    ((int *)&g_GameState.screenParams)[2] = 1;
    ScreenFilter_Clear();
    PrimFilter_ClearFlags(4);
    g_GameState.flags &= 0x30800;
    g_GameState.flags |= GAME_FIELD_ACTIVE;
    Path_GetDir(scriptPath, dirPath);
    Save_RecalcParams(g_Save.servantLevel);
    Save_FillMasterMp();
    Save_FillServantHpMp();
    Script_LoadFile(&scene->script, scriptPath);
    scene->script.subCount = 0x20;
    scene->script.subs = (Script *)__vec_new(0, scene->script.subCount, 0xE0, (void *)Script_Init);
    for (int i = 0; i < scene->script.subCount; i++) {
        scene->script.subs[i].owner = &scene->script;
        scene->script.subs[i].base = scene->script.base;
    }
    scene->script.varCount = 0x40;
    scene->script.vars = (int *)Mem_NewArray(scene->script.owner->varCount * 4);
    memset(scene->script.vars, 0, scene->script.varCount * 4);
    scene->script.taskCount = 0x54;
    scene->script.tasks = (RenderTask *)__vec_new(0, scene->script.taskCount, 0x1E0, 0);
    for (int i = 0; i < scene->script.taskCount; i++) {
        RenderTask_Clear(&scene->script.tasks[i]);
    }
    BgField_Open(id);
    scene->script.pc = Script_RunAt(&scene->script, scene->script.pc);
    Field_LoadMapTextures(id);
    if (g_GameState.flags & GAME_DUNGEON) {
        if (!Area_GetStartFloor(g_GameState.area)) {
            scene->flags |= 0x100;
        }
        Field_ResetSceneFlags();
        FieldStatus_Init();
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        Hunting_LoadAssets();
        DungeonMenu_Open();
        DungeonDamage_Open();
        TexBank_Load("interface/dungeon/shar_arena.txb", 0x109, 0);
    }
    FieldTrigger_Init();
    ScreenFx_SaveOrRestore(0);
    scene->battle.battleArea = Area_GetBattleArea(g_GameState.area);
}
