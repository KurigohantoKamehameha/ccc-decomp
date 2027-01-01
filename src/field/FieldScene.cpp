#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/unsized.h"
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
#include "game/force_inline.h"
#include "game/actor_flags.h"
#include "game/field_obj.h"
#include "game/field_status.h"
#include "game/actor_kinds.h"
#include "game/ai_events.h"
#ifdef CCC_PORT
#include "quick_save.h"
#endif
#ifdef CCC_PORT
#include "../dialog/small_picture.h"
#endif

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern char s_shab_pay_01[UNSIZED], s_E_RED_01[UNSIZED], s_E_RED_02[UNSIZED];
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
        FieldScene_Open(g_FieldScene);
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
        FieldScene_Close((Addr)g_FieldScene);
}

int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = FieldScene_IsClosed((Addr)g_FieldScene);
    return r0;
}

void FieldScene_Draw(Addr fieldScene)
{
    int state;
    int current;
    if (CharaRes_AllReady()) {
        if (!Event_Get()) {
            RenderTask_DrawAll((Addr) & ((FieldScene *)fieldScene)->script);
            state = ((FieldScene *)fieldScene)->state;
        } else {
            Event_Draw((Event *)Event_Get());
            state = ((FieldScene *)fieldScene)->state;
        }
        current = state;
        if (current < 8) {
            if (state < 7) {
                return;
            }
        } else if (current != 0xD) {
            return;
        }
        BgField_DrawCurrent();
        MainMenu_Draw((MainMenu *)MainMenu_GetInstance());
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

unsigned int *FieldScene_GetPoint(Addr fieldScene, int index, unsigned int *out)
{
    unsigned int *entry;
    unsigned int offset;
    int *table;
    table = (int *)AS_POINTER(((FieldScene *)fieldScene)->pointTable);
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
    g_Camera->actorKind = ACTOR_KIND_PLAYER;
    g_Camera->flags |= CAMERA_DIRTY;
    g_Camera->yawMin = 0.0f;
    g_Camera->yawMax = 360.0f;
    g_Camera->flags |= CAMERA_DIRTY;
    actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor) {
        rot.y = Actor_GetYaw((Actor *)actor) + 3.1415927f;
    }
    g_Camera->angles = rot;
    GameCamera_SetRoll(g_Camera, 0.0f);
    g_Camera->flags = CAMERA_JUMP;
    ((int *)fieldScene)[0x6C / 4] = 0;
}

void FieldScene_UpdatePadToggle(Field *fieldScene)
{
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[PAD_START].pressed == PAD_PRESSED) & 0xFF) {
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
    fieldScene->state = FIELD_STATE_IDLE;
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

void FieldScene_Close(Addr fieldScene)
{
    FieldScene_Destroy();
}

int FieldScene_IsClosed(Addr arg0)
{
    return 1;
}

static inline bool PadPressed(int index)
{
    return g_Pad.btn[index].pressed == PAD_PRESSED;
}

static inline bool HasFlag80(FieldScene *field)
{
    return (field->flags & FIELD_BACKLOG_OPEN) != 0;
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
    Task_AddChild(g_RootTask, task);
    Task_SetPriority(task, 3);
}

FORCE_INLINE void OpenMainMenu()
{
#ifdef CCC_PORT
    SmallPicture_Request();
#endif
    if (!(g_GameState.flags & GAME_MAIN_MENU_LOCKED)) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
        if (actor && !(actor->stateFlags & ACTOR_STATE_BUSY)) {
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
}

#ifdef CCC_PORT
static bool CanOpenMenu(FieldScene *field)
{
    Actor *actor;
    if (Event_IsActive() || !ScreenFx_IsFadeDone() || !ScreenFx_IsFieldFadeDone() || g_GameState.pauseMode ||
        Event_Get())
        return false;
    if (!(field->flags & FIELD_CONTROLS_ENABLED))
        return false;
    if (g_GameState.flags & (GAME_BATTLE_PENDING | GAME_BATTLE_START | GAME_AREA_CHANGE | GAME_MAIN_MENU_LOCKED))
        return false;
    actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    return actor && !(actor->stateFlags & ACTOR_STATE_BUSY) && (Flag_Get(0x1E) || !Flag_Get(FLAG_MAIN_MENU_LOCKED));
}
#endif

FORCE_INLINE void OpenFieldMenu()
{
    if (g_GameState.flags & GAME_DUNGEON) {
        if (!Flag_Get(FLAG_DUNGEON_MENU_LOCKED)) {
            Field_HideObjective();
            if (!(g_GameState.flags & GAME_DUNGEON_MENU_LOCKED)) {
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor && !(actor->stateFlags & ACTOR_STATE_BUSY) && DungeonMenu_Show())
                    GameState_Set(1);
            }
        }
    } else if (!Flag_Get(FLAG_SELECT_LOCKED)) {
        Field_HideObjective();
        if (Select_Show())
            GameState_Set(1);
    }
}

FORCE_INLINE void OpenBacklog(FieldScene *field)
{
    if (PadPressed(PAD_SQUARE) & !HasFlag80(field)) {
        unsigned int flags = g_GameState.flags;
        if (!(flags & GAME_SCREEN_OPEN) && !(flags & (GAME_TITLE | GAME_AREA_CHANGE)))
            Backlog_OpenCurrent();
    }
}

FORCE_INLINE void EnterBattle(FieldScene *field, unsigned int flags)
{
    int deleteFlags;
    g_GameState.pauseMode = 0;
    g_GameState.flags = flags & ~GAME_BATTLE_START;
    deleteFlags = 0;
    if (field->enemyKind == 2 || field->enemyKind == 3)
        deleteFlags = FIELD_OBJ_SPAWNED_BY_ACTOR;
    FieldObj_DeleteByFlags(deleteFlags);
    DungeonHud_ClearLog();
    DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
    Battle_New(&field->battle);
    FieldScene_SetEnabled(field, 0, 1);
}

FORCE_INLINE void UpdateFieldScript(FieldScene *field, unsigned int flags)
{
    if (!(field->flags & FIELD_BACKLOG_OPEN) && !(flags & 0x20000000)) {
        FieldScene_UpdatePadToggle((Field *)field);
        if (!Event_Get()) {
            if (g_GameState.pauseMode == 0)
                Script_Update(&field->script, 0);
            RenderTask_UpdateAll((MobLayout *)&field->script);
        }
    }
}

void FieldScene_Update(Field *fieldArg)
{
    FieldScene *field = (FieldScene *)fieldArg;
    switch (field->state) {
    case FIELD_STATE_IDLE:
        break;
    case FIELD_STATE_REQUEST_RESIDENT: {
        int nextState = FIELD_STATE_REQUEST_LEVEL;
        if (Field_RequestResidentPak(field->areaId))
            nextState = FIELD_STATE_LOAD_RESIDENT;
        field->state = nextState;
        break;
    }
    case FIELD_STATE_LOAD_RESIDENT:
        if (Field_IsResidentPakReady()) {
            Field_LoadResident();
            field->state = FIELD_STATE_REQUEST_LEVEL;
        }
        break;
    case FIELD_STATE_REQUEST_LEVEL: {
        int nextState = FIELD_STATE_REQUEST_MAP;
        if (Field_RequestLevelPak(field->areaId))
            nextState = FIELD_STATE_LOAD_LEVEL;
        field->state = nextState;
        break;
    }
    case FIELD_STATE_LOAD_LEVEL:
        if (Field_IsLevelPakReady()) {
            Field_LoadLevelData();
            field->state = FIELD_STATE_REQUEST_MAP;
        }
        break;
    case FIELD_STATE_REQUEST_MAP:
        BgField_RequestMapPak(field->areaId);
        Field_RequestSubMapPak(field->areaId, -1, -1);
        field->state = FIELD_STATE_LOAD_MAP;
        break;
    case FIELD_STATE_LOAD_MAP:
        if (Field_IsMapPakReady() && Field_IsSubMapPakReady()) {
            FieldScene_Load((Scene *)field, field->areaId);
            field->state = FIELD_STATE_RUNNING;
        }
        break;
    case FIELD_STATE_RUNNING:
        BgField_UpdateCurrent();
        FieldEffect_RemoveFinished();
#ifdef CCC_PORT
        QuickSave_Update(field->areaId, CanOpenMenu(field));
#endif
        if (!Event_IsActive()) {
            if (ScreenFx_IsFadeDone() && ScreenFx_IsFieldFadeDone() && g_GameState.pauseMode == 0 && !Event_Get()) {
                Field_UpdateObjectiveTimer();
                if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(PAD_TRIANGLE)) {
                    if (!(field->flags & FIELD_CONTROLS_ENABLED))
                        return;
                    OpenMainMenu();
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(PAD_SQUARE)) {
                    if (!(field->flags & FIELD_CONTROLS_ENABLED))
                        return;
                    OpenFieldMenu();
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && PadPressed(PAD_START)) {
                    if (!(field->flags & FIELD_CONTROLS_ENABLED))
                        return;
                    Field_ShowObjective();
                }
            }
        } else {
            if (g_GameState.pauseMode)
                return;
            OpenBacklog(field);
        }
        {
            unsigned int flags = g_GameState.flags;
            if (flags & GAME_BATTLE_START) {
                EnterBattle(field, flags);
                return;
            }
            UpdateFieldScript(field, flags);
        }
        MainMenu_UpdateDigits((MainMenu *)MainMenu_GetInstance());
        if (g_GameState.pauseMode == 0 && !Event_IsActive())
            FieldStatus_Update();
        break;
    case FIELD_STATE_UNLOAD:
        if (!Event_Get()) {
            FieldScene_Unload(field);
            Field_ReleaseSubMapPak();
            BgField_ReleaseMapPak();
            field->state = FIELD_STATE_RELEASE_LEVEL;
        }
        break;
    case FIELD_STATE_RELEASE_LEVEL:
        Field_ReleaseLevelIfChanged();
        field->state = FIELD_STATE_RELEASE_RESIDENT;
        break;
    case FIELD_STATE_RELEASE_RESIDENT:
        Field_ReleaseResidentIfChanged();
        field->state = FIELD_STATE_REQUEST_RESIDENT;
        break;
    case 11:
    case 12:
        break;
    case FIELD_STATE_FADE_OUT:
        BgField_UpdateCurrent();
        if (ScreenFx_IsFieldFadeDone()) {
            field->state = FIELD_STATE_UNLOAD;
            field->fadeOutFrames = 0;
        }
        break;
    }
    if (Event_Get())
        Event_Update((Event *)Event_Get());
}

FORCE_INLINE void SetEnemyUnit(FieldScene *fieldScene, Actor *enemy)
{
    fieldScene->battle.unitParams[1] = (*(int *)&enemy->data);
    fieldScene->battle.modelVariants[1] = enemy->modelVariant;
    fieldScene->battle.costumes[1] = enemy->variant;
    if (enemy->battleEnemyId != -1) {
        Addr r = CharaParam_FindIndex(enemy->battleEnemyId);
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

FORCE_INLINE void ClearBattleUnit(FieldScene *fieldScene, int slot)
{
    fieldScene->battle.unitParams[slot] = 0;
    fieldScene->battle.paramIds[slot] = -1;
    fieldScene->battle.modelVariants[slot] = 1;
    fieldScene->battle.costumes[slot] = -1;
}

FORCE_INLINE void SetLinkedUnit(FieldScene *fieldScene, int slot, REF(Actor) & actor)
{
    fieldScene->battle.unitParams[slot] = (*(int *)&actor->data);
    fieldScene->battle.paramIds[slot] = actor->charaId;
    fieldScene->battle.modelVariants[slot] = actor->modelVariant;
    fieldScene->battle.costumes[slot] = actor->variant;
}

FORCE_INLINE void SetBattleUnit(FieldScene *fieldScene, int slot, Actor *actor)
{
    fieldScene->battle.unitParams[slot] = (*(int *)&actor->data);
    fieldScene->battle.paramIds[slot] = actor->charaId;
    fieldScene->battle.modelVariants[slot] = actor->modelVariant;
    fieldScene->battle.costumes[slot] = actor->variant;
}

void FieldScene_StartBattle(FieldScene *fieldScene, Actor *player, Actor *enemy, int flags, int isEvent, float arg5)
{
    if (fieldScene->flags & 0x400) {
        return;
    }
    Sound_StopEffects(g_Sound);
    ActorMgr_DeleteStepEffects();
    if (enemy->fx) {
        FieldEffect_Delete((Addr)enemy->fx);
        enemy->fx = 0;
    }
    fieldScene->battle.flags &= ~(BATTLE_ENEMY_STUNNED | BATTLE_ENEMY_STUNNED_LONGER);
    fieldScene->battle.turnLimit = 0;
    fieldScene->battle.flags = flags | fieldScene->battle.flags;
    g_GameState.flags &= ~(GAME_BATTLE_PENDING | GAME_BATTLE_FADE);
    fieldScene->battle.flags &= ~(BATTLE_FROM_FIELD | BATTLE_FROM_EVENT);
    if (!isEvent) {
        g_GameState.flags |= GAME_BATTLE_PENDING;
        fieldScene->battle.flags |= BATTLE_FROM_FIELD;
    } else {
        g_GameState.flags |= GAME_BATTLE_FADE;
        fieldScene->battle.flags |= BATTLE_FROM_EVENT;
    }
    FieldScene_ClearPadToggle(fieldScene);
    if (enemy->safeTime) {
        if ((*(int *)&enemy->reactions) & 0x40) {
            fieldScene->battle.flags |= BATTLE_ENEMY_STUNNED_LONGER;
        } else {
            fieldScene->battle.flags |= BATTLE_ENEMY_STUNNED;
        }
    }
    fieldScene->battle.battleId = -1;
    if (player->partner) {
        SetLinkedUnit(fieldScene, 0, player->partner);
        fieldScene->battle.slotIds[0] = player->partner->id;
    }
    if (enemy->partner) {
        SetLinkedUnit(fieldScene, 1, enemy->partner);
    } else {
        SetEnemyUnit(fieldScene, enemy);
    }
    if (player->leader) {
        SetLinkedUnit(fieldScene, 2, player->leader);
    } else if (player->partner) {
        SetBattleUnit(fieldScene, 2, player);
    } else {
        ClearBattleUnit(fieldScene, 2);
    }
    if (enemy->leader) {
        SetLinkedUnit(fieldScene, 3, enemy->leader);
    } else if (enemy->partner) {
        SetBattleUnit(fieldScene, 3, enemy);
    } else {
        ClearBattleUnit(fieldScene, 3);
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
    if (player->kind == ACTOR_KIND_PLAYER || player->kind == ACTOR_KIND_SERVANT) {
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
        int *offset = &((int *)AS_POINTER(scene->scriptTable))[scriptId];
        Script_RunAt(script, (int *)(scene->script.base + *offset));
    }
    return 1;
}

struct T {
    char pad[0x140];

    T(int a, int b, int c) { ScriptTask_Ctor((ScriptTask *)this, a, b, c); }

    static void *operator new(NewSize n) { return Mem_New(n); }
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
    REF(struct Node) next;
    int f4;
    REF(void) obj;
} Node;

struct Iter {
    REF(Node) n;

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

FORCE_INLINE void ResetBattleCamera()
{
    if (g_Camera) {
        g_Camera->flags |= CAMERA_JUMP;
        GameCamera_SetRoll(g_Camera, 0.0f);
        GameCamera_SetFov(g_Camera, 0.7853982f);
        g_Camera->flags |= CAMERA_APPROACHING;
        g_Camera->approachFrames = 5;
        g_Camera->prevMode = g_Camera->mode;
        g_Camera->mode = CAMERA_MODE_FOLLOW;
        GameCamera_HaltShake(g_Camera);
    }
}

FORCE_INLINE void DefeatEnemy(FieldScene *fieldScene, Actor *actor)
{
    int id;
    if (actor->assetFlags & 1) {
        actor->stateFlags |= 0x200;
        Actor_SetAction(actor, 0x17, 0);
    } else {
        actor->flags |= ACTOR_DEFEATED;
        Actor_SetAction(actor, ACTION_DEFEATED, 0);
    }
    id = fieldScene->enemyRank;
    if (id != EnemyId_GetRank(actor->charaId, actor->id)) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
        if (actor)
            actor->aiEvents |= AI_EVENT_ENEMY_RANK_CHANGED;
    }
}

FORCE_INLINE void ResumeEnemy(FieldScene *fieldScene, Actor *actor)
{
    if (actor) {
        if (fieldScene->battle.outcome != BATTLE_WON)
            actor->safeTime = 0;
        if (!(actor->flags & 0x20000000) && fieldScene->battle.outcome == BATTLE_WON) {
            DefeatEnemy(fieldScene, actor);
        }
    }
}

FORCE_INLINE void ResumeChaser(FieldScene *fieldScene)
{
    int anim = 0;
    int blinkTime = 0;
    Actor *actor = Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
    if (actor) {
        if (fieldScene->battle.outcome == BATTLE_WON) {
            anim = ACTION_DEFEATED;
            if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                blinkTime = 150;
        } else {
            actor->aiEvents |= AI_EVENT_RIVAL_BATTLE_OVER;
        }
        if (blinkTime)
            actor->blinkTime = blinkTime;
        actor->flags |= ACTOR_HAS_PRIMARY_ACTION;
        actor->primaryAction = anim;
        if (actor->partner) {
            if (blinkTime)
                actor->partner->blinkTime = blinkTime;
            actor->partner->flags |= ACTOR_HAS_PRIMARY_ACTION;
            actor->partner->primaryAction = anim;
        }
    }
}

FORCE_INLINE void RewardPlayer(FieldScene *fieldScene, Actor *player, Actor *actor, Actor *target)
{
    int isSpecial = 0;
    if (strcmp(actor->name, s_shab_pay_01) == 0) {
        player->aiEvents |= AI_EVENT_BEAT_SHAB_PAY;
        isSpecial = 1;
    } else if (strcmp(actor->name, s_E_RED_01) == 0) {
        fieldScene->redEnemyWins++;
        player->aiEvents |= AI_EVENT_BEAT_RED_ENEMY;
        isSpecial = 1;
    } else if (strcmp(actor->name, s_E_RED_02) == 0) {
        fieldScene->redEnemyWins++;
        player->aiEvents |= AI_EVENT_BEAT_RED_ENEMY;
        isSpecial = 1;
    } else if (strcmp(actor->name, "E_RED_03") == 0) {
        fieldScene->redEnemyWins++;
        player->aiEvents |= AI_EVENT_BEAT_RED_ENEMY;
        isSpecial = 1;
    }
    if (!isSpecial) {
        if (fieldScene->battle.flags & 0x8000) {
            fieldScene->battle.flags &= ~0x8000;
            player->aiEvents |= 0x4000000;
        } else {
            if (!Actor_CompareLevel(target, actor))
                player->aiEvents |= AI_EVENT_BEAT_STRONGER_ENEMY;
            else
                player->aiEvents |= AI_EVENT_WON_BATTLE;
        }
        if (fieldScene->battle.flags & 0x200000) {
            fieldScene->battle.flags &= ~0x200000;
            player->aiEvents |= 0x8000000;
        }
    }
}

FORCE_INLINE void WinFieldBattle(FieldScene *fieldScene, Actor *player, Actor *actor)
{
    Actor *target;
    player->autoWinCount++;
    if (!player->partner)
        target = player;
    else
        target = player->partner;
    RewardPlayer(fieldScene, player, actor, target);
}

FORCE_INLINE void ResumePlayer(FieldScene *fieldScene, Actor *player)
{
    int anim = 0;
    if (fieldScene->battle.outcome == BATTLE_LOST) {
        if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
            if (g_Save.servantHp <= 0)
                g_Save.servantHp = 1;
        } else {
            player->blinkTime = 150;
            anim = ACTION_DEFEATED;
            FieldStatus_Remove(FIELD_STATUS_POISON);
        }
    } else if (fieldScene->battle.outcome == BATTLE_ESCAPED) {
        Actor *actor;
        player->blinkTime = 150;
        if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
            player->aiEvents |= AI_EVENT_ESCAPED;
        actor = Actor_FindByKind(fieldScene->enemyKind);
        if (actor) {
            actor->blinkTime = 150;
            Actor_ResetAiDash(actor);
        }
    } else {
        int kind = fieldScene->enemyKind;
        if (kind != ACTOR_KIND_RIVAL_MASTER && kind != ACTOR_KIND_RIVAL_SERVANT) {
            Actor *actor = Actor_FindByKind(kind);
            if (actor) {
                WinFieldBattle(fieldScene, player, actor);
            }
        } else {
            player->aiEvents |= AI_EVENT_RIVAL_BATTLE_OVER;
        }
    }
    player->flags |= ACTOR_HAS_PRIMARY_ACTION;
    player->primaryAction = anim;
    player->footprintDelay = 4;
    if (player->partner) {
        player->partner->flags |= ACTOR_HAS_PRIMARY_ACTION;
        player->partner->primaryAction = anim;
        player->partner->footprintDelay = 4;
    }
    player->autoBattleTimer += 3;
}

FORCE_INLINE void SuspendField()
{
    (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_ACTIVE;
    (*(u32 *)&g_GameState.flags) |= GAME_FIELD_SUSPENDED;
    Event_SetActive(1);
    if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE)
        ScreenFx_StartFade(0, 0xFF000000, 1, 0);
}

FORCE_INLINE void ResumeField()
{
    (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_SUSPENDED;
    (*(u32 *)&g_GameState.flags) &= ~GAME_BATTLE_PENDING;
    if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
        Addr event;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_ACTIVE;
        event = Event_Get();
        if (event) {
            Event_StartLoad((Event *)event);
            ScreenFx_StartFade(0xFF000000, 0xFF000000, 1, 0);
        }
    } else {
        (*(u32 *)&g_GameState.flags) |= 0x30;
    }
}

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
        if (enabled == 0)
            SuspendField();
        return;
    }
    if (enabled == 0) {
        SuspendField();
        return;
    }
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player)
        ResumePlayer(fieldScene, player);
    int kind = fieldScene->enemyKind;
    if (kind == ACTOR_KIND_RIVAL_MASTER || kind == ACTOR_KIND_RIVAL_SERVANT)
        ResumeChaser(fieldScene);
    else
        ResumeEnemy(fieldScene, Actor_FindByKind(kind));
    ResumeField();
    ResetBattleCamera();
    ActorMgr_ExpireTimers();
    if (!FieldTrap_IsPoisonOn())
        FieldStatus_Remove(FIELD_STATUS_POISON);
    if (!FieldTrap_IsZoneOn()) {
        Addr bgField = BgField_Get();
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
            scene->flags |= FIELD_WITHOUT_FLOORS;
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
