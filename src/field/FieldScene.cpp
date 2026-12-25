#include "game/field_scene.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/backlog_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bpt_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/choice_funcs.h"
#include "game/dialog_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_menu_funcs.h"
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
#include "game/screen_filter_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_state.h"
#include "game/script_task_funcs.h"
#include "game/select_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/treasure_funcs.h"
#include "game/ui_funcs.h"

extern "C" {
extern char D_08A20338[];
extern char D_08A2037C[1];
extern char D_08A20388[1];
extern char D_08A203A0[1];
extern void *__vec_new(void *, int, int, void *);
extern char s_shab_pay_01[1], s_E_RED_01[1], s_E_RED_02[1];
}

void FieldScene_DestroyStub(void)
{
}

struct T;

bool FieldScene_Create(unsigned char a)
{
    if (!g_FieldScene) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x210);
        if (p) {
            FieldScene_Ctor((FieldScene *)p, a);
            r = p;
        }
        g_FieldScene = (FieldScene *)r;
        FieldScene_Init((FieldScene *)g_FieldScene);
        Field_SetSkipNext(a);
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

void FieldScene_Draw(int param_1)
{
    int iVar1;
    int new_var;
    unsigned int uVar2;
    iVar1 = CharaRes_AllReady();
    if (iVar1 != 0) {
        iVar1 = Event_Get();
        if (iVar1 == 0) {
            RenderTask_DrawAll(param_1 + 0x80);
            iVar1 = *((int *)(param_1 + 0x4c));
        } else {
            uVar2 = Event_Get();
            Event_Draw(uVar2);
            iVar1 = *((int *)(param_1 + 0x4c));
        }
        new_var = iVar1;
        if (new_var < 8) {
            if (iVar1 < 7) {
                return;
            }
        } else if (new_var != 0xd) {
            return;
        }
        BgField_DrawCurrent();
        uVar2 = (unsigned int)MainMenu_GetInstance();
        MainMenu_Draw((MainMenuView *)uVar2);
    }
}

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

unsigned int *FieldScene_GetPoint(int param_1, int param_2, unsigned int *param_3)
{
    unsigned int *puVar1;
    unsigned int new_var2;
    int *new_var;
    int *piVar2;
    piVar2 = *((int **)(param_1 + 0x54));
    new_var = (int *)0x0;
    if (((piVar2 == new_var) || ((*piVar2) <= param_2)) != 0) {
        return (unsigned int *)0x0;
    }
    puVar1 = (unsigned int *)((*((int *)(param_1 + 0xc4))) + (new_var2 = piVar2[param_2 + 1]));
    *param_3 = *puVar1;
    return puVar1 + 1;
}

struct L {
    int n;
    int off[1];
};

int FieldScene_FindPoint(FieldScene *fieldScene, char *name)
{
    struct L *l = (L *)fieldScene->pointNames;
    int i, n;
    if (!l)
        return 0;
    n = l->n;
    for (i = 0; i < n; i++) {
        int k = l->off[i];
        if (strcmp(name, fieldScene->script.base + k) == 0)
            return i;
    }
    return -1;
}

void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param)
{
    scene->battle = *param;
}

void FieldScene_UpdatePadToggle(Field *arg0)
{
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[1].pressed == 0) & 0xFF) {
            (*(unsigned char *)((char *)arg0 + 0x1F1)) =
                (unsigned char)((*(unsigned char *)((char *)arg0 + 0x1F1)) == 0);
        }
    } else {
        FieldScene_ClearPadToggle((FieldScene *)arg0);
    }
}

struct S {
    char pad[0x1F1];
    unsigned char padToggle;
};

void FieldScene_ClearPadToggle(FieldScene *fieldScene)
{
    S *s = (S *)fieldScene;
    s->padToggle = 0;
}

void FieldScene_StartFadeIn(FieldScene *fieldScene)
{
    int t = fieldScene->fadeInFrames;
    if (t > 0) {
        if (!fieldScene->whiteFade) {
            ScreenFx_StartFieldFade(0xFF000000, 0, t);
            return;
            return;
        }
        ScreenFx_StartFieldFade(0xFFFFFFFF, 0xFFFFFF, t);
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
        Script_PrepareSub((Script *)(((char *)fieldScene + 128)), fieldScene->subScript);
        Script_RunAt((Script *)(((char *)fieldScene + 128)), (int *)((unsigned int *)(fieldScene->script.pc)));
    }
}

FieldScene *FieldScene_Ctor(FieldScene *fieldScene, unsigned char k)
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
    fieldScene->skipNext = k;
    fieldScene->padToggle = 0;
    fieldScene->fadeOutFrames = 0;
    fieldScene->fadeInFrames = 0;
    fieldScene->whiteFade = 0;
    fieldScene->scriptFlag = 0;
    return fieldScene;
}

void FieldScene_Dtor(FieldScene *fieldScene, int f)
{
    if (fieldScene) {
        fieldScene->vtable = (void *)FieldScene_vtable;
        Script_Dtor((Script *)((char *)fieldScene + 0x80), 2);
        Task_Dtor((Task *)fieldScene, 0);
        if (f & 1)
            Mem_Free(fieldScene);
    }
}

struct T {
    char pad[0x140];

    T(int a, int b, int c) { ScriptTask_Ctor((ScriptTask *)this, a, b, c); }

    static void *operator new(unsigned int n) { return Mem_New(n); }
};

void FieldScene_Open(FieldScene *fieldScene)
{
    g_GameState.startArea = g_GameState.nextArea != -1 ? g_GameState.nextArea : 0x47;
    T *t = new T(0x20, 1, 1);
    fieldScene->screenTask = t;
    if (t)
        ScriptTask_LoadFile((ScriptTask *)t, D_08A20338);
}

int FieldScene_IsOpen(void *arg0)
{
    return 1;
}

void FieldScene_Close(int a)
{
    FieldScene_Destroy();
}

int FieldScene_IsClosed(int arg0)
{
    return 1;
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

void FieldScene_SetEnabled(FieldScene *self, unsigned char mode, int skip)
{
    Task_SetEnabled((Task *)self, mode);
    Iter it;
    for (it = Iter(((Node *)self->children)->next); it != Iter(((Node *)self->children)); ++it) {
        if (it->obj)
            Task_SetEnabled((Task *)it->obj, mode);
    }
    Chara_SetTaskEnabled(mode);
    ScreenFx_SaveOrRestore(mode);
    if (skip) {
        if (mode == 0) {
            GameState *gameState = &g_GameState;
            (*(u32 *)&gameState->flags) &= ~0x10;
            (*(u32 *)&gameState->flags) |= 8;
            Event_SetActive(1);
            if ((*(u32 *)&gameState->flags) & 0x2000)
                ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        return;
    }
    if (mode == 0) {
        (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_ACTIVE;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_SUSPENDED;
        Event_SetActive(1);
        if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE)
            ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        return;
    }
    {
        Actor *me = Actor_FindByKind(0);
        if (me) {
            int anim = 0;
            if (self->battle.outcome == 1) {
                if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
                    if (g_Save.servantHp <= 0)
                        g_Save.servantHp = 1;
                } else {
                    me->blinkTime = 150;
                    anim = 0x11;
                    FieldStatus_Remove(3);
                }
            } else if (self->battle.outcome == 2) {
                Actor *actor;
                me->blinkTime = 150;
                if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                    me->aiEvents |= 0x40000000;
                actor = Actor_FindByKind(self->enemyKind);
                if (actor) {
                    actor->blinkTime = 150;
                    Actor_ResetAiDash(actor);
                }
            } else {
                int kind = self->enemyKind;
                if (kind != 2 && kind != 3) {
                    Actor *actor = Actor_FindByKind(kind);
                    if (actor) {
                        Actor *t;
                        int hit;
                        me->autoWinCount++;
                        if (!me->partner)
                            t = me;
                        else
                            t = me->partner;
                        hit = 0;
                        if (strcmp(actor->name, s_shab_pay_01) == 0) {
                            me->aiEvents |= 0x10000000;
                            hit = 1;
                        } else if (strcmp(actor->name, s_E_RED_01) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(actor->name, s_E_RED_02) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(actor->name, D_08A2037C) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        }
                        if (!hit) {
                            if (self->battle.flags & 0x8000) {
                                self->battle.flags &= ~0x8000;
                                me->aiEvents |= 0x4000000;
                            } else {
                                if (!Actor_CompareLevel(t, actor))
                                    me->aiEvents |= 4;
                                else
                                    me->aiEvents |= 1;
                            }
                            if (self->battle.flags & 0x200000) {
                                self->battle.flags &= ~0x200000;
                                me->aiEvents |= 0x8000000;
                            }
                        }
                    }
                } else {
                    me->aiEvents |= 0x10;
                }
            }
            me->flags |= 2;
            me->primaryAction = anim;
            me->footprintDelay = 4;
            if (me->partner) {
                me->partner->flags |= 2;
                me->partner->primaryAction = anim;
                me->partner->footprintDelay = 4;
            }
            me->autoBattleTimer += 3;
        }
    }
    {
        int kind = self->enemyKind;
        if (kind == 2 || kind == 3) {
            int anim = 0;
            int hp = 0;
            Actor *actor = Actor_FindByKind(2);
            if (actor) {
                if (!self->battle.outcome) {
                    anim = 0x11;
                    if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                        hp = 150;
                } else {
                    actor->aiEvents |= 0x10;
                }
                if (hp)
                    actor->blinkTime = hp;
                actor->flags |= 2;
                actor->primaryAction = anim;
                if (actor->partner) {
                    if (hp)
                        actor->partner->blinkTime = hp;
                    actor->partner->flags |= 2;
                    actor->partner->primaryAction = anim;
                }
            }
        } else {
            Actor *actor = Actor_FindByKind(kind);
            if (actor) {
                if (self->battle.outcome)
                    actor->safeTime = 0;
                if (!(actor->flags & 0x20000000) && !self->battle.outcome) {
                    int id;
                    if (actor->assetFlags & 1) {
                        actor->stateFlags |= 0x200;
                        Actor_SetAction(actor, 0x17, 0);
                    } else {
                        actor->flags |= 0x80;
                        Actor_SetAction(actor, ACTION_DEFEATED, 0);
                    }
                    id = self->enemyRank;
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
        int ev;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_ACTIVE;
        ev = Event_Get();
        if (ev) {
            Event_StartLoad((Event *)ev);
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
        int bg = BgField_Get();
        if (bg)
            BgField_DeleteGroundEffect((BgField *)bg);
    }
}

typedef struct Scene {
    char pad00[0x48];
    unsigned int flags;
    int state;
    int areaId;
    int pointTable;
    int pointNames;
    char pad5C[0x24];
    int script;
    int speed;
    int pc;
    char pad8C[0x38];
    void *base;
    int varCount;
    void *vars;
    char padD0[0x28];
    int subCount;
    Script *subs;
    int f100;
    int taskCount;
    RenderTask *tasks;
    char pad10C[0x48];
    Script *parentScript;
    char pad158[0x70];
    int battleArea;
} Scene;

void FieldScene_Load(Scene *scene, int id)
{
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    char buf3[0x10];
    int i;
    scene->flags = 0;
    scene->pointTable = 0;
    scene->pointNames = 0;
    EffectSystem_Open();
    sprintf(buf0, D_08A20388, id);
    Path_GetDir(buf0, buf2);
    Path_GetFileName(buf2, buf3);
    g_GameState.area = atoi(buf3);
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
    Path_GetDir(buf0, buf1);
    Save_RecalcParams(g_Save.servantLevel);
    Save_FillMasterMp();
    Save_FillServantHpMp();
    Script_LoadFile((Script *)&scene->script, buf0);
    scene->subCount = 0x20;
    scene->subs = (Script *)__vec_new(0, scene->subCount, 0xE0, (void *)Script_Init);
    for (int i = 0; i < scene->subCount; i++) {
        scene->subs[i].owner = (Script *)&scene->script;
        scene->subs[i].base = (char *)scene->base;
    }
    scene->varCount = 0x40;
    scene->vars = Mem_NewArray(scene->parentScript->varCount * 4);
    memset(scene->vars, 0, scene->varCount * 4);
    scene->taskCount = 0x54;
    scene->tasks = (RenderTask *)__vec_new(0, scene->taskCount, 0x1E0, 0);
    for (int i = 0; i < scene->taskCount; i++) {
        RenderTask_Clear(&scene->tasks[i]);
    }
    BgField_Open(id);
    scene->pc = (int)Script_RunAt((Script *)&scene->script, (int *)scene->pc);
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
        TexBank_Load(D_08A203A0, 0x109, 0);
    }
    FieldTrigger_Init();
    ScreenFx_SaveOrRestore(0);
    scene->battleArea = Area_GetBattleArea(g_GameState.area);
}

int FieldScene_GetAreaId(FieldScene *fieldScene)
{
    return fieldScene->areaId;
}
