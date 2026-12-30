#include "game/event.h"
#include "game/actor.h"
#include "game/actor_flags.h"
#include "game/actor_funcs.h"
#include "game/array_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_entry.h"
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
#include "game/field_scene.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/move_select_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/render_task_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"

extern "C" {
extern char EventActorRestore_Ctor[];
extern char EventHiddenActor_Ctor[];
}

void Event_SetActive(int active)
{
    g_ScriptContext.eventActive = active & 0xFF;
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

void Event_Open(int scriptOffset)
{
    ActorMgr_DeleteStepEffects();
    FieldEffect_DeleteById(0x11F4004);
    FieldEffect_DeleteById(0x11F4005);
    if (!g_Event) {
        struct T *event = 0;
        struct T *memory = (struct T *)Mem_New(0x1D0);
        if (memory) {
            Event_Ctor(memory, scriptOffset);
            event = memory;
        }
        g_Event = (Event *)event;
    }
}

void Event_Close(void)
{
    if (g_Event) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll(g_Event->res, 0);
        EventRes_ReleaseAllPaks(g_Event->res);
        if (g_Event->res) {
            EventRes_Dtor(g_Event->res, 3);
            g_Event->res = 0;
        }
        Script_Release(&g_Event->script);
        Event_Dtor(g_Event, 3);
        g_Event = 0;
    }
}

void Event_Update(Event *event)
{
    switch (event->state) {
    case EVENT_IDLE:
        break;
    case EVENT_REQUESTED:
        event->state = EVENT_LOADING;
        break;
    case EVENT_LOADING:
        if (Event_IsPakReady(event)) {
            Event_LoadFiles(event->res);
            Event_StartMotions(event);
            event->state = EVENT_RUNNING;
        }
        break;
    case EVENT_PREPARE_SCRIPT:
        Event_PrepareScript(event);
        event->state = EVENT_RUNNING;
        break;
    case EVENT_RUNNING: {
        Script *script;
        if (g_GameState.pauseMode)
            break;
        if (Field_HasFlag(FIELD_BACKLOG_OPEN))
            break;
        if (g_GameState.flags & 0x20000000)
            break;
        event->script.pc = Script_RunAt(&event->script, event->script.pc);
        script = Field_GetScript();
        if (script) {
            int i;
            for (i = 0; i < script->subCount; i++) {
                if (event->skip && (i == 12 || i == 20))
                    continue;
                Script_UpdateSub(script, i);
            }
            RenderTask_UpdateAll((MobLayout *)script);
        }
        if (!event->script.pc)
            event->state = EVENT_DONE;
        break;
    }
    case 5:
        break;
    case EVENT_DONE:
        EventRes_ReleaseActors(event->res);
        FieldEffect_DeleteEventEffects();
        Event_RestoreActors(event);
        Event_Close();
        break;
    }
}

void Event_Draw(Event *event)
{
    Script *script = Field_GetScript();
    if (script)
        RenderTask_DrawAll((int)script);
    Event_DrawPictures(event);
}

int Event_IsPakReady(Event *event)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Event_ReleaseRes(Event *event)
{
    FieldEffect_DeleteEventEffects();
    EventRes_ReleaseAll(event->res, 1);
    EventRes_ReleasePaks(event->res);
}

void Event_StartLoad(Event *event)
{
    EventRes_RequestPaks(event->res);
    event->state = EVENT_REQUESTED;
}

void Event_SetBusy(Event *event)
{
    event->skip = 1;
}

void Event_ClearBusy(Event *event)
{
    event->skip = 0;
}

void Event_LoadPak(Event *event, int *name)
{
    if (event->replaceNextPak != 0) {
        EventRes_ReplacePak(event->res, (const char *)name);
        event->replaceNextPak = 0;
    } else {
        ActorMgr_DeleteStepEffects();
        EventRes_ReleaseById(event->res, 0, 0);
        EventRes_ReleasePakById(event->res, 0);
        EventRes_RequestPak(event->res, (const char *)name, 0, 0, 0);
    }
    event->state = EVENT_REQUESTED;
}

void Event_RequestOutfitPak(Event *event, int kind)
{
    int id = -1;
    int pakKind = kind;
    if (pakKind >= 6 && pakKind < 9) {
        char name[0x80];
        if (g_Save.playerId == 0) {
            sprintf(name, "ev_d_man_%04d_%02d", kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 1;
            else if (kind == 7)
                id = g_Save.playerOutfit + 5;
            else if (kind == 8)
                id = g_Save.playerOutfit + 9;
        } else {
            sprintf(name, "ev_d_wma_%04d_%02d", kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 0xD;
            else if (kind == 7)
                id = g_Save.playerOutfit + 0x11;
            else if (kind == 8)
                id = g_Save.playerOutfit + 0x15;
        }
        if (EventRes_HasPakId(event->res, id) == 0) {
            EventRes_RequestPak(event->res, name, id, 0, 0);
            event->state = EVENT_REQUESTED;
        }
    }
}

void Event_RequestSakuraPak(Event *event, int kind)
{
    int id = -1;
    int pakKind = kind;
    if (pakKind >= 6 && pakKind < 9) {
        char name[0x80];
        sprintf(name, "ev_d_sak_%04d_%02d", kind, Var_Get(VAR_SAKURA_COSTUME));
        if (kind == 6)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x55;
        else if (kind == 7)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x59;
        else if (kind == 8)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x5D;
        if (EventRes_HasPakId(event->res, id) == 0) {
            EventRes_RequestPak(event->res, name, id, 0, 0);
            event->state = EVENT_REQUESTED;
        }
    }
}

void Event_RequestServantExPak(Event *event, int costume)
{
    char name[128];
    Save *save;
    int servantId;
    int id;
    int i;
    memset(name, 0, 0x80);
    save = &g_Save;
    if (save->servantId == CHARA_ELIZABETH_PARTNER)
        servantId = save->chosenServantId;
    else
        servantId = save->servantId;
    if (servantId == 0x11) {
        sprintf(name, "chara_pack_ner%d_ex", costume);
        id = 0x61;
    } else if (servantId == 0x12) {
        sprintf(name, "chara_pack_emi%d_ex", costume);
        id = 0x62;
    } else if (servantId == 0x13) {
        sprintf(name, "chara_pack_tam%d_ex", costume);
        id = 0x63;
    } else {
        sprintf(name, "chara_pack_gil%d_ex", costume);
        id = 0x64;
    }
    EventRes_RequestPak(event->res, name, id, 1, 0);
    for (i = 0; i < 0x3C; i++) {
        int pakId = i + 0x19;
        if (EventRes_HasPakId(event->res, pakId) == 0)
            continue;
        pakId = EventRes_GetServantPakGroup(event->res, pakId);
        if (pakId == -1)
            continue;
        if (costume != save->chosenServantCostume)
            Event_RequestCharaPak(event, pakId, 1, costume, 0);
    }
    event->state = EVENT_LOADING;
}

void Event_RequestPlayerPak(Event *event, int version)
{
    if (version == 2) {
        int id = -1;
        char name[128];
        Save *save;
        int playerOutfit;
        memset(name, 0, 0x80);
        save = &g_Save;
        playerOutfit = save->playerOutfit;
        if (save->playerId == 0) {
            sprintf(name, "chara_pack_man%d_%d", playerOutfit, version);
            id = playerOutfit + 0x65;
        } else {
            int one = 1;
            if (save->playerId == one) {
                sprintf(name, "chara_pack_wma%d_%d", playerOutfit, version);
                id = playerOutfit + 0x69;
            }
        }
        EventRes_RequestPak(event->res, name, id, 1, 0);
        event->state = EVENT_LOADING;
    }
}

void Event_RequestServantPak(Event *event, int version)
{
    if (version == 2) {
        char name[128];
        int servantId;
        int costume;
        int id;
        Save *save;
        memset(name, 0, 0x80);
        save = &g_Save;
        servantId = save->servantId;
        if (servantId == 0x26) {
            servantId = save->chosenServantId;
            costume = save->chosenServantCostume;
        } else {
            costume = save->servantCostume;
        }
        if (servantId == 0x11) {
            sprintf(name, "chara_pack_ner%d_%d", costume, version);
            id = 0x6D;
        } else if (servantId == 0x12) {
            sprintf(name, "chara_pack_emi%d_%d", costume, version);
            id = 0x6E;
        } else if (servantId == 0x13) {
            sprintf(name, "chara_pack_tam%d_%d", costume, version);
            id = 0x6F;
        } else {
            sprintf(name, "chara_pack_gil%d_%d", costume, version);
            id = 0x70;
        }
        EventRes_RequestPak(event->res, name, id, 1, 0);
        event->state = EVENT_LOADING;
    }
}

void Event_ReloadServant(Event *event, int kind)
{
    int costume = kind;
    int oldCostume = g_Save.chosenServantCostume;
    Actor *actor = Actor_FindByName("servant");
    if (actor) {
        Vec3WA pos, rot;
        int group = actor->group;
        int actorKind = actor->kind;
        int id = actor->id;
        int linkId = actor->linkId;
        int modelVariant = Actor_GetModelVariant(actor);
        int paramIndex = CharaParam_FindIndex(id);
        int level = Chara_GetLevel(actor);
        Vec3WA *position = Actor_BackupPos(actor);
        if (position)
            pos = *position;
        Vec3WA *result = (Vec3WA *)Actor_GetRotation(actor);
        if (result)
            rot = *result;
        int role = -1;
        char *params = 0;
        Chara_ReleaseResources(actor, 1);
        int charaData = (int)CharaData_Find(id);
        if (charaData)
            CharaData_Free((CharacterData *)charaData);
        if (actorKind == 1) {
            params = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, costume);
            role = 1;
        }
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(group, actorKind, id, role, linkId, paramIndex, 1, (int)params, level, 0, costume, modelVariant,
            -1, 0, 0, 1, 1, 1, 1);
        actor = Actor_FindByName("servant");
        if (actor) {
            Actor_SetPosVec(actor, &pos);
            Actor_SetRotationVec(actor, &rot);
            if (kind != oldCostume) {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(event->res, id) && EventRes_GetServantPakIndex(event->res, id) != costume) {
                        EventRes_ReleaseById(event->res, id, 0);
                        EventRes_ReleasePakById(event->res, id);
                    }
                }
                Event_LoadFiles2(event->res);
            } else {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(event->res, id) && EventRes_GetServantPakIndex(event->res, id) == costume) {
                        EventRes_ReleaseById(event->res, id, 0);
                        Event_LoadFilesById(event->res, id);
                    }
                }
            }
        }
    }
}

void Event_ReloadServantEx(Event *event, int costume)
{
    Actor *actor = Actor_FindByName("servant");
    if (actor) {
        Vec3WA pos, rot;
        int group = actor->group;
        int actorKind = actor->kind;
        int id = actor->id;
        int linkId = actor->linkId;
        int modelVariant = Actor_GetModelVariant(actor);
        int paramIndex = CharaParam_FindIndex(id);
        int level = Chara_GetLevel(actor);
        int assetFlags = actor->assetFlags;
        Vec3WA *position = Actor_BackupPos(actor);
        if (position)
            pos = *position;
        Vec3WA *result = (Vec3WA *)Actor_GetRotation(actor);
        if (result)
            rot = *result;
        int role = -1;
        char *params = 0;
        Chara_ReleaseResources(actor, 1);
        int charaData = (int)CharaData_Find(id);
        if (charaData)
            CharaData_Free((CharacterData *)charaData);
        switch (actorKind) {
        case 1:
            params = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, costume);
            role = 1;
        }
        if (BgField_IsCurrentServantName()) {
            Field_ReleaseMapResources();
            Field_ReleaseSubMapPak();
            Field_RequestSubMapPak(BgField_GetId(), -1, costume);
        }
        if (assetFlags & 2) {
            EventRes_ReleaseServantExPak(event->res);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(group, actorKind, id, role, linkId, paramIndex, 1, (int)params, level, 0, costume,
                modelVariant, -1, 0, 0, 0, 0, 0, 1);
        } else {
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(group, actorKind, id, role, linkId, paramIndex, 1, (int)params, level, 0, costume,
                modelVariant, -1, 0, 0, 0, 0, 0, 0);
        }
        CharaPack_SetPosition(actorKind, (const CharaPackVector *)&pos);
        CharaPack_SetRotation(actorKind, (const CharaPackVector *)&rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (EventRes_HasPakId(event->res, id)) {
                EventRes_ReleaseById(event->res, id, 0);
                EventRes_ReleasePakById(event->res, id);
                int servantPakGroup = EventRes_GetServantPakGroup(event->res, id);
                if (EventRes_GetServantPakIndex(event->res, id) == costume)
                    Event_RequestCharaPak(event, servantPakGroup, 0, costume, 0);
            }
        }
        event->state = EVENT_LOADING;
    }
}

int Event_LoadMapTextures(Event *event)
{
    if (Event_IsPakReady(event)) {
        if (BgField_IsCurrentServantName())
            Field_LoadMapTextures(BgField_GetId());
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

void Event_SetPictureNegatePriority(Event *event, int id)
{
    EventPicture *picture = Event_FindPicture(event, id);
    if (!picture)
        return;
    picture->negatePriority = 1;
}

struct Vec3WView : Vec3W {
    Vec3WView(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

void Event_PlayCamera(Event *event, int index)
{
    if (EventRes_GetCount(event->res, 6) < index)
        return;
    void *camBank = (void *)EventRes_GetCamBank(event->res, index)->handle;
    if (!camBank)
        return;
    int anim = (int)CamBank_Find((CamBank *)camBank, 0);
    if (anim) {
        float zero = 0;
        Vec3WView pos(zero, zero, zero);
        GameCamera *camera = g_Camera;
        int loops = 0;
        GameCamera_SetMode(camera, 12, 0);
        camera->camAnim = anim;
        camera->camAnimTime = zero;
        camera->camAnimPaused = 0;
        camera->camAnimLoop = loops;
        camera->moveTarget = pos;
        camera->moveYaw = zero;
        camera->moveScale = 1.0f;
        camera->flags = camera->flags | CAMERA_DIRTY;
    }
}

void Event_PlayCameraAt(Event *event, int index, Vec3W *pos, float yaw)
{
    if (EventRes_GetCount(event->res, 6) < index)
        return;
    void *camBank = (void *)EventRes_GetCamBank(event->res, index)->handle;
    if (!camBank)
        return;
    int anim = (int)CamBank_Find((CamBank *)camBank, 0);
    if (anim) {
        GameCamera *camera = g_Camera;
        int loops = 0;
        GameCamera_SetMode(camera, 12, 0);
        camera->camAnim = anim;
        camera->camAnimTime = 0.0f;
        camera->camAnimPaused = 0;
        camera->camAnimLoop = loops;
        camera->moveTarget = *pos;
        camera->moveYaw = yaw;
        camera->moveScale = 1.0f;
        camera->flags = camera->flags | CAMERA_DIRTY;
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

void Event_DisableActors(Event *event)
{
    EventRes_DisableActors(event->res);
}

void Event_AddActor(Event *event, int id, int motion)
{
    EventRes_AddActor(event->res, id, motion, 0);
    EventRes_LoadPendingMotions(event->res);
}

void Event_AttachMotions(Event *event, Actor *actor)
{
    EventRes_AttachMotions(event->res, actor);
}

void Event_AddActorRestore(Event *event, int actorId, int level, int who)
{
    int count = event->restoreCount;
    if (count < 10) {
        for (int i = 0; i < count; i++) {
            if (event->restores[i].actorId == actorId)
                return;
        }
        event->restores[count].actorId = actorId;
        event->restores[count].level = level;
        event->restores[count].who = who;
        event->restoreCount = count + 1;
    }
}

void Event_SetKeepActorsVisible(Event *event, unsigned char isVisible)
{
    event->keepActorsVisible = isVisible;
}

#define NULL 0

void Event_HideActors(Event *event)
{
    for (int i = 0; i < ActorMgr_Count(-1); i++) {
        Actor *actor = Actor_GetAt(i);
        if (actor && CharaId_IsEnemy(actor->id) && !(actor->stateFlags & ACTOR_STATE_DISABLED)) {
            actor->stateFlags |= ACTOR_STATE_DISABLED;
            Event_AddHiddenActor(event, actor);
        }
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

void Event_ShowActors(int *event)
{
    int i;
    for (i = 0; i < ((O *)event)->n; i++) {
        if (((O *)event)->ids[i].v >= 0) {
            Actor *actor = Actor_FindByKind(((O *)event)->ids[i].v);
            actor->stateFlags = actor->stateFlags & ~ACTOR_STATE_DISABLED;
        }
        ((O *)event)->ids[i] = H();
    }
    ((O *)event)->n = 0;
}

void Event_SetReplaceNextPak(Event *event)
{
    event->replaceNextPak = 1;
}

int Event_RefreshPaks(Event *event, int kind)
{
    int requested = EventRes_RefreshCharaPaks(event->res, kind);
    if (!requested)
        return requested;
    event->state = EVENT_LOADING;
    return requested;
}

int Event_IsNotLoading(Event *event)
{
    return event->state != EVENT_LOADING;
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

void Event_PrepareScript(Event *event)
{
    Script *script = Field_GetScript();
    event->script.base = script->base;
    event->script.exitCode = script->exitCode;
    event->script.owner = script->owner;
    Script_PrepareSub(&event->script, event->scriptOffset);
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

void Event_AddHiddenActor(Event *event, Actor *actor)
{
    if (event->hiddenActorCount >= 20)
        return;
    event->hiddenActors[event->hiddenActorCount] = actor->kind;
    event->hiddenActorCount++;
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

void *Event_Ctor(void *event, int scriptOffset)
{
    int i;
    ((CtorView *)event)->state = 4;
    ((CtorView *)event)->scriptOffset = 0;
    __vec_new(((CtorView *)event)->a8, 10, 0xC, EventActorRestore_Ctor);
    ((CtorView *)event)->restoreCount = 0;
    ((CtorView *)event)->keepActorsVisible = 0;
    __vec_new(((CtorView *)event)->hiddenActors, 20, 4, EventHiddenActor_Ctor);
    ((CtorView *)event)->hiddenActorCount = 0;
    ((CtorView *)event)->replaceNextPak = 0;
    Script_Init((Script *)((CtorView *)event)->script);
    ((CtorView *)event)->res = 0;
    ((CtorView *)event)->skip = 0;
    ((CtorView *)event)->scriptOffset = scriptOffset;
    ((CtorView *)event)->res = new X;
    for (i = 0; i < 20; i++)
        ((CtorView *)event)->hiddenActors[i] = CtorH(-1);
    Event_PrepareScript((Event *)((CtorView *)event));
    return event;
}

void Event_Dtor(Event *event, int flag)
{
    if (event) {
        Script_Dtor(&event->script, 2);
        if (flag & 1)
            Mem_Free(event);
    }
}

void Event_Setup(int id)
{
    Event_Open(id);
}

void Event_CloseCurrent(void)
{
    Event_Close();
}

void Event_RefreshCurrentPaks(int costume)
{
    void *event = (void *)Event_Get();
    if (event)
        Event_RefreshPaks((Event *)event, costume);
}

int Event_IsCurrentNotLoading(void)
{
    Event *event = (Event *)Event_Get();
    return event ? Event_IsNotLoading(event) : 1;
}

void Event_SetCurrentBusy(void)
{
    void *event = (void *)Event_Get();
    if (event)
        Event_SetBusy((Event *)event);
}

void Event_ClearCurrentBusy(void)
{
    void *event = (void *)Event_Get();
    if (event)
        Event_ClearBusy((Event *)event);
}

void Event_LoadFiles(EventRes *eventRes)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        EventLoadCmd *cmd;
        EventLoadList *list;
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
        sprintf(path, "event/%s.bin", base);
        key = eventRes->files[i].id;
        list = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!list)
            continue;
        EventRes_AddPak(eventRes, list, key);
        cmd = list->cmds;
        for (j = 0; j < list->count; j++, cmd++) {
            if (!cmd)
                continue;
            switch (cmd->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)cmd->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, cmd->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, cmd->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, cmd->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, cmd->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)cmd->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)cmd->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, cmd->charaId, cmd->variant, key);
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
        EventLoadCmd *cmd;
        EventLoadList *list;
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
        sprintf(path, "event/%s.bin", base);
        key = eventRes->files2[i].id;
        list = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!list)
            continue;
        EventRes_AddPak(eventRes, list, key);
        cmd = list->cmds;
        for (j = 0; j < list->count; j++, cmd++) {
            if (!cmd)
                continue;
            switch (cmd->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)cmd->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, cmd->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, cmd->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, cmd->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, cmd->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)cmd->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)cmd->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, cmd->charaId, cmd->variant, key);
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
        EventLoadCmd *cmd;
        EventLoadList *list;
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
        sprintf(path, "event/%s.bin", base);
        key = eventRes->files2[i].id;
        list = (EventLoadList *)File_Load(path, 0, 0, -1, 0, 0);
        if (!list)
            continue;
        EventRes_AddPak(eventRes, list, key);
        cmd = list->cmds;
        for (j = 0; j < list->count; j++, cmd++) {
            if (!cmd)
                continue;
            switch (cmd->type) {
            case 0:
                EventRes_AddModel(eventRes, (int)cmd->data, key);
                break;
            case 2:
                EventRes_AddPicture(eventRes, cmd->data, key);
                break;
            case 1:
                EventRes_AddTexture(eventRes, cmd->data, key);
                break;
            case 3:
                EventRes_AddMotion(eventRes, cmd->data, key);
                break;
            case 4:
                EventRes_AddEffectFile(eventRes, cmd->data, key);
                break;
            case 5:
                if (g_Sound)
                    EventRes_AddSoundBank(eventRes, (int)cmd->data, key);
                break;
            case 6:
                EventRes_AddCamBank(eventRes, (int)cmd->data, key);
                break;
            case 7:
                if (eventRes->ready)
                    EventRes_AddActor(eventRes, cmd->charaId, cmd->variant, key);
                break;
            }
        }
        return;
    }
}

void Event_RequestCharaPak(Event *event, int scene, unsigned char replaces, int costumeArg, unsigned char isAsync)
{
    char buf[0x80];
    int pakId = -1;
    int costume = costumeArg;
    int sceneId;
    int costumeId;
    if (costumeArg == -1) {
        if (g_Save.servantId == CHARA_ELIZABETH_PARTNER) {
            costume = g_Save.chosenServantCostume;
        } else {
            costume = g_Save.servantCostume;
        }
    }
    sceneId = scene;
    costumeId = costume;
    if (sceneId >= 6 && sceneId < 9) {
        int chosenServantId = g_Save.chosenServantId;
        if (chosenServantId == 0x11) {
            sprintf(buf, "ev_d_ner_%04d_%02d", scene, costumeId);
            if (scene == 6) {
                pakId = costume + 0x19;
            } else if (scene == 7) {
                pakId = costume + 0x1E;
            } else if (scene == 8) {
                pakId = costume + 0x23;
            }
        } else if (chosenServantId == 0x12) {
            sprintf(buf, "ev_d_emi_%04d_%02d", scene, costumeId);
            if (scene == 6) {
                pakId = costume + 0x28;
            } else if (scene == 7) {
                pakId = costume + 0x2D;
            } else if (scene == 8) {
                pakId = costume + 0x32;
            }
        } else if (chosenServantId == 0x13) {
            sprintf(buf, "ev_d_tam_%04d_%02d", scene, costumeId);
            if (scene == 6) {
                pakId = costume + 0x37;
            } else if (scene == 7) {
                pakId = costume + 0x3C;
            } else if (scene == 8) {
                pakId = costume + 0x41;
            }
        } else {
            sprintf(buf, "ev_d_gil_%04d_%02d", scene, costumeId);
            if (scene == 6) {
                pakId = costume + 0x46;
            } else if (scene == 7) {
                pakId = costume + 0x4B;
            } else if (scene == 8) {
                pakId = costume + 0x50;
            }
        }
        if (EventRes_HasPakId(event->res, pakId) == 0) {
            EventRes_RequestPak(event->res, buf, pakId, replaces, isAsync);
            event->state = 1;
        }
    }
}

struct E {
    int id, lv, who;

    E() {}

    E(int a, int b, int c) : id(a), lv(b), who(c) {}
};

struct Q {
    char p[8];
    E e[10];
    int n;
    unsigned char keepActorsVisible;
};

void Event_RestoreActors(Event *event)
{
    for (int i = 0; i < ((Q *)event)->n; i++) {
        int costume = ((Q *)event)->e[i].who;
        int variant = ((Q *)event)->e[i].lv;
        Actor *actor = Actor_FindById(((Q *)event)->e[i].id);
        if (actor) {
            Vec3WA pos, rot;
            int scriptEntry = actor->scriptEntry;
            int group = actor->group;
            int kind = actor->kind;
            int id = actor->id;
            int linkId = actor->linkId;
            int index = CharaParam_FindIndex(id);
            int level = Chara_GetLevel(actor);
            Vec3WA *position = Actor_BackupPos(actor);
            if (position)
                pos = *position;
            Vec3WA *rotation = (Vec3WA *)Actor_GetRotation(actor);
            if (rotation)
                rot = *rotation;
            bool isAsync = actor->async;
            int slot = -1;
            char *params = 0;
            Chara_ReleaseResources(actor, 1);
            int data = (int)CharaData_Find(id);
            if (data)
                CharaData_Free((CharacterData *)data);
            if (kind == 0) {
                params = ((char *)&g_Save.masterId);
                Var_Set(VAR_PLAYER_OUTFIT, costume);
                slot = 0;
            } else if (kind == 1) {
                params = ((char *)&g_Save.servantParam);
                Var_Set(VAR_SERVANT_COSTUME, costume);
                slot = 1;
            } else if (kind == 2)
                slot = 2;
            else if (kind == 3)
                slot = 3;
            else if (kind >= 4)
                slot = 4;
            if (variant < 1)
                variant = 1;
            else if (variant >= 5)
                variant = 4;
            bool hasAltData = CharaPack_GetAltData(id);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(group, kind, id, slot, linkId, index, 1, (int)params, level, 0, costume, variant, -1, 0, 0,
                hasAltData, 0, 0, isAsync);
            actor = Actor_FindById(((Q *)event)->e[i].id);
            if (actor) {
                actor->scriptEntry = scriptEntry;
                Actor_SetPosVec(actor, &pos);
                Actor_SetRotationVec(actor, &rot);
                if (!event->keepActorsVisible)
                    Actor_ShowByName(Chara_GetName(((Q *)event)->e[i].id), 0);
            }
        } else {
            CharaPackInfo *info = (CharaPackInfo *)CharaPack_FindByCharaId(((Q *)event)->e[i].id);
            if (info) {
                info->costume = costume;
                info->variant = variant;
                CharaPack_Release2ByCharaId(((Q *)event)->e[i].id);
            }
        }
        ((Q *)event)->e[i] = E(-1, 0, -1);
    }
    ((Q *)event)->n = 0;
}

void MoveSelect_LoadAssets(void)
{
    Vec3A center;

    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    LayoutRes_Load("interface/select/i_select.dat", 0x41, 1);
    TexBank_Load("interface/select/i_select.txb", 0x112, 0);
    ResTable_Add("interface/select/i_select.mob", 0x18);
    Mob_MoveRootParts(LayoutRes_Get(0x41, 1), &center);
    Mob_SetFrame(LayoutRes_Get(0x41, 1), 0x112);
    Mob_SetPriority(LayoutRes_Get(0x41, 1), 12);
}
