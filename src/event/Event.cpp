#include "game/event.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/event_file.h"
#include "game/event_funcs.h"
#include "game/event_globals.h"
#include "game/event_model_funcs.h"
#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/event_res_globals.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/var_funcs.h"
#include "game/vec.h"

extern "C" {
extern char D_089BD774[1];
extern char D_089BD788[1];
extern char D_089BD79C[1];
extern char D_089BD7B0[1];
extern char D_089BD7C4[1];
extern char D_089BD7D8[1];
extern char D_089BD7EC[1];
extern char D_089BD800[1];
extern char D_089BD814[1];
extern char D_089BD828[1];
extern char D_089BD83C[1];
extern char D_089BD850[1];
extern char D_089BD864[1];
extern char EventActorRestore_Ctor[];
extern char EventHiddenActor_Ctor[];
extern void __vec_new(void *, int, int, void *);
}

void Event_SetActive(int p0)
{
    g_ScriptContext.eventActive = (p0 & 0xFF);
}

unsigned char Event_IsActive(void)
{
    return g_ScriptContext.eventActive;
}

int Event_Get(void)
{
    return (int)g_Event;
}

struct T;

void Event_Open(int a)
{
    ActorMgr_DeleteStepEffects();
    FieldEffect_DeleteById(0x11F4004);
    FieldEffect_DeleteById(0x11F4005);
    if (!g_Event) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x1D0);
        if (p) {
            Event_Ctor(p, a);
            r = p;
        }
        g_Event = (Event *)r;
    }
}

void Event_Close(void)
{
    if ((*(int *)&g_Event) != 0) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll((EventRes *)(*(unsigned int *)((*(int *)&g_Event) + 0x1c0)), 0);
        EventRes_ReleaseAllPaks((EventRes *)(char *)(*(unsigned int *)((*(int *)&g_Event) + 0x1c0)));
        if (*(int *)((*(int *)&g_Event) + 0x1c0) != 0) {
            EventRes_Dtor(*(int *)((*(int *)&g_Event) + 0x1c0), 3);
            *(unsigned int *)((*(int *)&g_Event) + 0x1c0) = 0;
        }
        Script_Release((Script *)(unsigned int *)((*(int *)&g_Event) + 0xe0));
        Event_Dtor((*(int *)&g_Event), 3);
        (*(int *)&g_Event) = 0;
    }
}

void Event_Update(Event *s)
{
    switch (s->state) {
    case EVENT_IDLE:
        break;
    case EVENT_REQUESTED:
        s->state = EVENT_LOADING;
        break;
    case EVENT_LOADING:
        if (Event_IsPakReady(s)) {
            Event_LoadFiles(s->res);
            Event_StartMotions(s);
            s->state = EVENT_RUNNING;
        }
        break;
    case EVENT_PREPARE_SCRIPT:
        Event_PrepareScript(s);
        s->state = EVENT_RUNNING;
        break;
    case EVENT_RUNNING: {
        Script *t;
        if (g_GameState.pauseMode)
            break;
        if (Field_HasFlag(0x80))
            break;
        if (g_GameState.flags & 0x20000000)
            break;
        s->script.pc = Script_RunAt(&s->script, s->script.pc);
        t = (Script *)Field_GetScript();
        if (t) {
            int i;
            for (i = 0; i < t->subCount; i++) {
                if (s->skip && (i == 12 || i == 20))
                    continue;
                Script_UpdateSub(t, i);
            }
            RenderTask_UpdateAll((MobLayout *)t);
        }
        if (!s->script.pc)
            s->state = EVENT_DONE;
        break;
    }
    case 5:
        break;
    case EVENT_DONE:
        EventRes_ReleaseActors(s->res);
        FieldEffect_DeleteEventEffects();
        Event_RestoreActors(s);
        Event_Close();
        break;
    }
}

void Event_Draw(int p0)
{
    int r0 = Field_GetScript();
    if (!(r0 == 0)) {
        RenderTask_DrawAll(r0);
    }
    Event_DrawPictures((Event *)p0);
}

int Event_IsPakReady(Event *event)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Event_ReleaseRes(Event *p0)
{
    FieldEffect_DeleteEventEffects();
    EventRes_ReleaseAll(p0->res, 0x1);
    EventRes_ReleasePaks(p0->res);
}

void Event_StartLoad(Event *p0)
{
    EventRes_RequestPaks(p0->res);
    p0->state = EVENT_REQUESTED;
}

void Event_SetBusy(Event *s)
{
    s->skip = 1;
}

void Event_ClearBusy(Event *s)
{
    s->skip = 0;
}

void Event_LoadPak(Event *e, int *arg)
{
    if (e->replaceNextPak != 0) {
        EventRes_ReplacePak(e->res, (const char *)arg);
        e->replaceNextPak = 0;
    } else {
        ActorMgr_DeleteStepEffects();
        EventRes_ReleaseById(e->res, 0, 0);
        EventRes_ReleasePakById(e->res, 0);
        EventRes_RequestPak(e->res, (const char *)arg, 0, 0, 0);
    }
    e->state = EVENT_REQUESTED;
}

void Event_FormatPakName(Event *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        if (g_Save.playerId == 0) {
            sprintf(name, D_089BD774, kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 1;
            else if (kind == 7)
                id = g_Save.playerOutfit + 5;
            else if (kind == 8)
                id = g_Save.playerOutfit + 9;
        } else {
            sprintf(name, D_089BD788, kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 0xD;
            else if (kind == 7)
                id = g_Save.playerOutfit + 0x11;
            else if (kind == 8)
                id = g_Save.playerOutfit + 0x15;
        }
        if (EventRes_HasPakId(e->res, id) == 0) {
            EventRes_RequestPak(e->res, name, id, 0, 0);
            e->state = EVENT_REQUESTED;
        }
    }
}

void Event_RequestSakuraPak(Event *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        sprintf(name, D_089BD79C, kind, Var_Get(VAR_SAKURA_COSTUME));
        if (kind == 6)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x55;
        else if (kind == 7)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x59;
        else if (kind == 8)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x5D;
        if (EventRes_HasPakId(e->res, id) == 0) {
            EventRes_RequestPak(e->res, name, id, 0, 0);
            e->state = EVENT_REQUESTED;
        }
    }
}

void Event_RequestServantExPak(Event *o, int lvl)
{
    char buf[128];
    Save *sv;
    int area;
    int id;
    int i;
    memset(buf, 0, 0x80);
    sv = &g_Save;
    if (sv->servantId == CHARA_ELIZABETH_PARTNER)
        area = sv->chosenServantId;
    else
        area = sv->servantId;
    if (area == 0x11) {
        sprintf(buf, D_089BD7B0, lvl);
        id = 0x61;
    } else if (area == 0x12) {
        sprintf(buf, D_089BD7C4, lvl);
        id = 0x62;
    } else if (area == 0x13) {
        sprintf(buf, D_089BD7D8, lvl);
        id = 0x63;
    } else {
        sprintf(buf, D_089BD7EC, lvl);
        id = 0x64;
    }
    EventRes_RequestPak(o->res, buf, id, 1, 0);
    for (i = 0; i < 0x3C; i++) {
        int k = i + 0x19;
        if (EventRes_HasPakId(o->res, k) == 0)
            continue;
        k = EventRes_GetServantPakGroup(o->res, k);
        if (k == -1)
            continue;
        if (lvl != sv->chosenServantCostume)
            Event_RequestCharaPak(o, k, 1, lvl, 0);
    }
    o->state = EVENT_LOADING;
}

void Event_RequestPlayerPak(Event *o, int k)
{
    if (k == 2) {
        int id = -1;
        char buf[128];
        Save *s;
        int n;
        memset(buf, 0, 0x80);
        s = &g_Save;
        n = s->playerOutfit;
        if (s->playerId == 0) {
            sprintf(buf, D_089BD800, n, k);
            id = n + 0x65;
        } else {
            int one = 1;
            if (s->playerId == one) {
                sprintf(buf, D_089BD814, n, k);
                id = n + 0x69;
            }
        }
        EventRes_RequestPak(o->res, buf, id, 1, 0);
        o->state = EVENT_LOADING;
    }
}

void Event_RequestServantPak(Event *o, int k)
{
    if (k == 2) {
        char buf[128];
        int area;
        int n;
        int id;
        Save *sv;
        memset(buf, 0, 0x80);
        sv = &g_Save;
        area = sv->servantId;
        if (area == 0x26) {
            area = sv->chosenServantId;
            n = sv->chosenServantCostume;
        } else {
            n = sv->servantCostume;
        }
        if (area == 0x11) {
            sprintf(buf, D_089BD828, n, k);
            id = 0x6D;
        } else if (area == 0x12) {
            sprintf(buf, D_089BD83C, n, k);
            id = 0x6E;
        } else if (area == 0x13) {
            sprintf(buf, D_089BD850, n, k);
            id = 0x6F;
        } else {
            sprintf(buf, D_089BD864, n, k);
            id = 0x70;
        }
        EventRes_RequestPak(o->res, buf, id, 1, 0);
        o->state = EVENT_LOADING;
    }
}

void Event_ReloadServant(Event *o, int kind)
{
    int who = kind;
    int old = g_Save.chosenServantCostume;
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n84 = Actor_GetModelVariant(a);
        int n80 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        Vec3WA *p = Actor_BackupPos(a);
        if (p)
            pos = *p;
        Vec3WA *q = (Vec3WA *)Actor_GetRotation(a);
        if (q)
            rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = (int)CharaData_Find(id);
        if (r)
            CharaData_Free((CharacterData *)r);
        if (k == 1) {
            w = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, who);
            x = 1;
        }
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(f18, k, id, x, f24, n80, 1, (int)w, m, 0, who, n84, -1, 0, 0, 1, 1, 1, 1);
        a = Actor_FindByName(D_089BD878);
        if (a) {
            Actor_SetPosVec(a, &pos);
            Actor_SetRotationVec(a, &rot);
            if (kind != old) {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) != who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        EventRes_ReleasePakById(o->res, id);
                    }
                }
                Event_LoadFiles2(o->res);
            } else {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) == who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        Event_LoadFilesById(o->res, id);
                    }
                }
            }
        }
    }
}

void Event_ReloadServantEx(Event *o, int kind)
{
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n = Actor_GetModelVariant(a);
        int n2 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        int f20 = a->assetFlags;
        Vec3WA *p = Actor_BackupPos(a);
        if (p)
            pos = *p;
        Vec3WA *q = (Vec3WA *)Actor_GetRotation(a);
        if (q)
            rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = (int)CharaData_Find(id);
        if (r)
            CharaData_Free((CharacterData *)r);
        switch (k) {
        case 1:
            w = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, kind);
            x = 1;
        }
        if (BgField_IsCurrentServantName()) {
            Field_ReleaseMapResources();
            Field_ReleaseSubMapPak();
            Field_RequestSubMapPak(BgField_GetId(), -1, kind);
        }
        if (f20 & 2) {
            EventRes_ReleaseServantExPak(o->res);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, (int)w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 1);
        } else {
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, (int)w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 0);
        }
        CharaPack_SetPosition(k, (const CharaPackVector *)&pos);
        CharaPack_SetRotation(k, (const CharaPackVector *)&rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (EventRes_HasPakId(o->res, id)) {
                EventRes_ReleaseById(o->res, id, 0);
                EventRes_ReleasePakById(o->res, id);
                int s = EventRes_GetServantPakGroup(o->res, id);
                if (EventRes_GetServantPakIndex(o->res, id) == kind)
                    Event_RequestCharaPak(o, s, 0, kind, 0);
            }
        }
        o->state = EVENT_LOADING;
    }
}

int Event_LoadMapTextures(int *arg0)
{
    if (Event_IsPakReady((Event *)arg0) != 0) {
        if (BgField_IsCurrentServantName() != 0) {
            Field_LoadMapTextures(BgField_GetId());
        }
        return 1;
    }
    return 0;
}

void Event_ShowPicture(Event *event, int id)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture->bank == id && picture->bank >= 0) {
                Surface_SetResource(&EventRes_GetPicture(event->res, i)->surface, id << 16);
                EventPicture *shown = EventRes_GetPicture(event->res, i);
                shown->surface.flags &= ~g_SurfaceHidden;
                break;
            }
        }
    }
}

void Event_HidePicture(Event *event, int id)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            if (EventRes_GetPicture(event->res, i)->bank == id && EventRes_GetPicture(event->res, i)->bank >= 0) {
                EventPicture *picture = EventRes_GetPicture(event->res, i);
                picture->surface.flags |= g_SurfaceHidden;
                break;
            }
        }
    }
}

void Event_SetPictureNegatePriority(int *arg0, int arg1)
{
    EventPicture *r0 = (EventPicture *)Event_FindPicture((Event *)arg0, arg1);
    if (r0 == 0) {
        return;
    }
    r0->negatePriority = 0x1;
}

struct Vec3WView : Vec3W {
    Vec3WView(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

void Event_PlayCamera(Event *o, int idx)
{
    if (EventRes_GetCount(o->res, 6) < idx)
        return;
    void *u = (void *)EventRes_GetCamBank(o->res, idx)->handle;
    if (!u)
        return;
    int target = (int)CamBank_Find((CamBank *)u, 0);
    if (target) {
        float zero = 0;
        Vec3WView pos(zero, zero, zero);
        GameCamera *c = g_Camera;
        int flag = 0;
        GameCamera_SetMode(c, 12, 0);
        c->camAnim = target;
        c->camAnimTime = zero;
        c->camAnimPaused = 0;
        c->camAnimLoop = flag;
        c->moveTarget = pos;
        c->moveYaw = zero;
        c->moveScale = 1.0f;
        c->flags = c->flags | 0x20;
    }
}

void Event_PlayCameraAt(Event *o, int idx, Vec3W *pos, float yaw)
{
    if (EventRes_GetCount(o->res, 6) < idx)
        return;
    void *u = (void *)EventRes_GetCamBank(o->res, idx)->handle;
    if (!u)
        return;
    int target = (int)CamBank_Find((CamBank *)u, 0);
    if (target) {
        GameCamera *c = g_Camera;
        int flag = 0;
        GameCamera_SetMode(c, 12, 0);
        c->camAnim = target;
        c->camAnimTime = 0.0f;
        c->camAnimPaused = 0;
        c->camAnimLoop = flag;
        c->moveTarget = *pos;
        c->moveYaw = yaw;
        c->moveScale = 1.0f;
        c->flags = c->flags | 0x20;
    }
}

void Event_PlayModels(Event *event)
{
    for (int i = 0; i < 10; i++) {
        if (EventRes_GetModel(event->res, i)->model && EventRes_GetModel(event->res, i)->f0 >= 0) {
            EventModel_Play((EventModel *)EventRes_GetModel(event->res, i)->model);
        }
    }
}

int Event_AreModelsDone(Event *event)
{
    int done = 0;
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (EventRes_GetModel(event->res, i)->model && EventRes_GetModel(event->res, i)->f0 >= 0 &&
            EventModel_IsDone((EventModel *)EventRes_GetModel(event->res, i)->model)) {
            count++;
        }
    }
    if (count == EventRes_GetCount(event->res, 10)) {
        done = 1;
    }
    return done;
}

void Event_ReleaseModels(Event *event)
{
    for (int i = 0; i < 10; i++) {
        if (EventRes_GetModel(event->res, i)->model && EventRes_GetModel(event->res, i)->f0 >= 0) {
            EventModel_Release((EventModel *)EventRes_GetModel(event->res, i)->model);
        }
    }
}

void Event_DisableActors(Event *s)
{
    EventRes_DisableActors(s->res);
}

void Event_AddActor(Event *p0, int p1, int p2)
{
    EventRes_AddActor(p0->res, p1, p2, 0);
    EventRes_LoadPendingMotions(p0->res);
}

void Event_AttachMotions(Event *s, Actor *actor)
{
    EventRes_AttachMotions(s->res, actor);
}

void Event_AddActorRestore(int param_1, int param_2, unsigned int param_3, unsigned int param_4)
{
    int iVar1;
    int new_var;
    int iVar2;
    int iVar3;
    iVar3 = *((int *)(param_1 + 0x80));
    iVar2 = 0;
    if (iVar3 < 10) {
        if (iVar2 < iVar3) {
            iVar1 = param_1;
            do {
                iVar2 = iVar2 + 1;
                if ((*((int *)(iVar1 + 8))) == param_2) {
                    return;
                }
                iVar1 = iVar1 + 0xc;
            } while (iVar2 < iVar3);
        }
        iVar2 = param_1 + (iVar3 * 0xc);
        *((int *)(iVar2 + 8)) = param_2;
        *((unsigned int *)(iVar2 + 0xc)) = param_3;
        new_var = iVar3 + 1;
        *((unsigned int *)(iVar2 + 0x10)) = param_4;
        *((int *)(param_1 + 0x80)) = new_var;
    }
}

void Event_SetKeepActorsVisible(Event *s, unsigned char x)
{
    s->keepActorsVisible = x;
}

#define NULL 0

void Event_HideActors(int arg0)
{
    int temp_a0;
    int var_s2;
    void *temp_v0;

    var_s2 = 0;
loop_1:
    if (var_s2 < ActorMgr_Count(-1)) {
        temp_v0 = Actor_GetAt(var_s2);
        if ((temp_v0 != NULL) && (CharaId_IsEnemy((*(int *)((char *)temp_v0 + 0x14))) != 0)) {
            temp_a0 = (*(int *)((char *)temp_v0 + 0x40));
            if (!(temp_a0 & 0x4000)) {
                (*(int *)((char *)temp_v0 + 0x40)) = (int)(temp_a0 | 0x4000);
                Event_AddHiddenActor((Event *)arg0, (Actor *)temp_v0);
            }
        }
        var_s2 += 1;
        goto loop_1;
    }
}

struct H {
    int v;

    H() : v(-1) {}
};

struct O {
    char p[0x88];
    H ids[20];
    int n;
};

void Event_ShowActors(int *o)
{
    int i;
    for (i = 0; i < ((O *)o)->n; i++) {
        if (((O *)o)->ids[i].v >= 0) {
            Actor *a = Actor_FindByKind(((O *)o)->ids[i].v);
            a->stateFlags = a->stateFlags & ~0x4000;
        }
        ((O *)o)->ids[i] = H();
    }
    ((O *)o)->n = 0;
}

void Event_SetReplaceNextPak(Event *s)
{
    s->replaceNextPak = 1;
}

int Event_RefreshPaks(Event *p0, int arg1)
{
    int r0 = EventRes_RefreshCharaPaks(p0->res, arg1);
    if (r0 == 0) {
        return r0;
    }
    p0->state = EVENT_LOADING;
    return r0;
}

int Event_IsNotLoading(Event *p0)
{
    return ((p0->state ^ 0x2) != 0);
}

int Event_HasEffectFile(Event *event, int id)
{
    int found = 0;
    int i;
    if (EventRes_GetCount(event->res, 4) > 0) {
        for (i = 0; i < 15; i++) {
            if ((int)EventRes_GetEffectFile(event->res, i)->data == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

void Event_PrepareScript(Event *o)
{
    Script *s = (Script *)Field_GetScript();
    o->script.base = s->base;
    o->script.exitCode = s->exitCode;
    o->script.owner = s->owner;
    Script_PrepareSub(&o->script, o->scriptOffset);
}

void Event_DrawPictures(Event *event)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < EventRes_GetCount(event->res, 2); i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture && picture->bank >= 0) {
                if (picture->negatePriority)
                    Surface_NegatePriority(&picture->surface);
                Surface_Draw(&picture->surface);
                if (picture->negatePriority)
                    Surface_RestorePriority(&picture->surface);
            }
        }
    }
}

void Event_StartMotions(Event *event)
{
    if (EventRes_GetMotionStartCount(event->res) > 0) {
        for (int i = 0; i < EventRes_GetMotionStartCount(event->res); i++) {
            EventMotionStart *start = EventRes_GetMotionStart(event->res, i);
            if (start->actorId < 0)
                continue;
            Actor *actor = Actor_FindById(start->actorId);
            if (!actor)
                continue;
            Actor_PlayMotion(actor, start->slot, start->motionId, 0.0f);
        }
        EventRes_ClearMotionStarts(event->res);
    }
}

EventPicture *Event_FindPicture(Event *event, int id)
{
    if (event->res && EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture && picture->bank == id && picture->bank >= 0) {
                return picture;
            }
        }
    }
    return 0;
}

void Event_AddHiddenActor(Event *p0, Actor *p1)
{
    if ((p0->hiddenActorCount < 20) == 0) {
        return;
    }
    p0->hiddenActors[p0->hiddenActorCount] = p1->kind;
    p0->hiddenActorCount = (p0->hiddenActorCount + 1);
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct CtorH {
    int v;

    CtorH(int x) : v(x) {}
};

struct X {
    char d[0x2D00];
    X();
};

struct CtorView {
    int state;
    int scriptOffset;
    char a8[0x78];
    int restoreCount;
    unsigned char keepActorsVisible;
    char p85[3];
    CtorH hiddenActors[20];
    int hiddenActorCount;
    unsigned char replaceNextPak;
    char pDD[3];
    char script[0xE0];
    X *res;
    unsigned char skip;
};

void *Event_Ctor(void *o, int a)
{
    int i;
    ((CtorView *)o)->state = 4;
    ((CtorView *)o)->scriptOffset = 0;
    __vec_new(((CtorView *)o)->a8, 10, 0xC, EventActorRestore_Ctor);
    ((CtorView *)o)->restoreCount = 0;
    ((CtorView *)o)->keepActorsVisible = 0;
    __vec_new(((CtorView *)o)->hiddenActors, 20, 4, EventHiddenActor_Ctor);
    ((CtorView *)o)->hiddenActorCount = 0;
    ((CtorView *)o)->replaceNextPak = 0;
    Script_Init((Script *)((CtorView *)o)->script);
    ((CtorView *)o)->res = 0;
    ((CtorView *)o)->skip = 0;
    ((CtorView *)o)->scriptOffset = a;
    ((CtorView *)o)->res = new X;
    for (i = 0; i < 20; i++)
        ((CtorView *)o)->hiddenActors[i] = CtorH(-1);
    Event_PrepareScript((Event *)((CtorView *)o));
    return ((CtorView *)o);
}

void Event_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Script_Dtor((Script *)(p0 + 224), 0x2);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}

void Event_Setup(int a)
{
    Event_Open(a);
}

void Event_CloseCurrent(void)
{
    Event_Close();
}

void Event_RefreshCurrentPaks(int a)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_RefreshPaks((Event *)p, a);
}

int Event_IsCurrentNotLoading(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Event_Get();
    var_v0 = 1;
    if (temp_v0 != 0) {
        var_v0 = Event_IsNotLoading((Event *)temp_v0);
    }
    return var_v0;
}

void Event_SetCurrentBusy(void)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_SetBusy((Event *)p);
}

void Event_ClearCurrentBusy(void)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_ClearBusy((Event *)p);
}

void Event_LoadFiles(EventRes *eventRes)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(eventRes->files[i].name))
            continue;
        if (eventRes->files[i].deferred == 1) {
            for (j = 0; j < 15; j++) {
                if (!strlen(eventRes->files2[j].name)) {
                    EventRes_CopyName(eventRes, &eventRes->files2[j], &eventRes->files[i]);
                    break;
                }
            }
            EventRes_ClearName(eventRes, &eventRes->files[i]);
            continue;
        }
        memset(name, 0, 0xFF);
        memset(base, 0, 0xFF);
        memset(path, 0, 0xFF);
        memcpy(name, eventRes->files[i].name, strlen(eventRes->files[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = eventRes->files[i].id;
        f = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!f)
            continue;
        EventRes_AddPak(eventRes, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c)
                continue;
            switch (c->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)c->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, c->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, (unsigned int)c->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, c->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)c->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, c->charaId, c->variant, key);
                break;
            }
        }
        for (j = 0; j < 15; j++) {
            if (!strlen(eventRes->files2[j].name)) {
                EventRes_CopyName(eventRes, &eventRes->files2[j], &eventRes->files[i]);
                break;
            }
        }
        EventRes_ClearName(eventRes, &eventRes->files[i]);
    }
}

void Event_LoadFiles2(EventRes *eventRes)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(eventRes->files2[i].name))
            continue;
        if (eventRes->files2[i].id < 25 || eventRes->files2[i].id >= 85)
            continue;
        if (!eventRes->files2[i].deferred)
            continue;
        eventRes->files2[i].deferred = 0;
        memset(name, 0, 0xFF);
        memset(base, 0, 0xFF);
        memset(path, 0, 0xFF);
        memcpy(name, eventRes->files2[i].name, strlen(eventRes->files2[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = eventRes->files2[i].id;
        f = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!f)
            continue;
        EventRes_AddPak(eventRes, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c)
                continue;
            switch (c->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)c->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, c->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, (unsigned int)c->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, c->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)c->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, c->charaId, c->variant, key);
                break;
            }
        }
    }
}

void Event_LoadFilesById(EventRes *eventRes, int id)
{
    char name[128];
    char base[128];
    char path[128];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *c;
        EventLoadList *f;
        if (!strlen(eventRes->files2[i].name))
            continue;
        if (eventRes->files2[i].id != id)
            continue;
        memset(name, 0, sizeof(name));
        memset(base, 0, sizeof(base));
        memset(path, 0, sizeof(path));
        memcpy(name, eventRes->files2[i].name, strlen(eventRes->files2[i].name) + 1);
        Path_GetFileName(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = eventRes->files2[i].id;
        f = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!f)
            continue;
        EventRes_AddPak(eventRes, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c)
                continue;
            switch (c->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)c->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, c->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, (unsigned int)c->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, c->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, c->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)c->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)c->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, c->charaId, c->variant, key);
                break;
            }
        }
        return;
    }
}

void Event_RequestCharaPak(Event *a0, int a1, unsigned char a2, int a3, unsigned char a4)
{
    char buf[0x80];
    int s4 = -1;
    int s5 = a3;
    int k;
    int base;
    if (a3 == -1) {
        if (g_Save.servantId == CHARA_ELIZABETH_PARTNER) {
            s5 = g_Save.chosenServantCostume;
        } else {
            s5 = g_Save.servantCostume;
        }
    }
    k = a1;
    base = s5;
    if (k >= 6 && k < 9) {
        int ch = g_Save.chosenServantId;
        if (ch == 0x11) {
            sprintf(buf, D_089BD724, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x19;
            } else if (a1 == 7) {
                s4 = s5 + 0x1E;
            } else if (a1 == 8) {
                s4 = s5 + 0x23;
            }
        } else if (ch == 0x12) {
            sprintf(buf, D_089BD738, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x28;
            } else if (a1 == 7) {
                s4 = s5 + 0x2D;
            } else if (a1 == 8) {
                s4 = s5 + 0x32;
            }
        } else if (ch == 0x13) {
            sprintf(buf, D_089BD74C, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x37;
            } else if (a1 == 7) {
                s4 = s5 + 0x3C;
            } else if (a1 == 8) {
                s4 = s5 + 0x41;
            }
        } else {
            sprintf(buf, D_089BD760, a1, base);
            if (a1 == 6) {
                s4 = s5 + 0x46;
            } else if (a1 == 7) {
                s4 = s5 + 0x4B;
            } else if (a1 == 8) {
                s4 = s5 + 0x50;
            }
        }
        if (EventRes_HasPakId(a0->res, s4) == 0) {
            EventRes_RequestPak(a0->res, buf, s4, a2, a4);
            a0->state = 1;
        }
    }
}
