#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/effect.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/game_camera.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/portrait_funcs.h"
#include "game/save.h"
#include "game/script_context_globals.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vec_ops.h"
#include "game/event.h"
#include "game/force_inline.h"
#include "game/actor_flags.h"

using namespace vec_ops;

inline void SetCamAnimLoop(bool loop)
{
    g_Camera->camAnimLoop = loop;
}

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    script->pc = AFTER_STRING(pc, size, words);
}

FORCE_INLINE void LoadEventMotions(Script *script, char *path)
{
    Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
    if (actor) {
        memset(path, 0, 0xFF);
        if (actor->variant >= 0)
            sprintf(path, "chr/%s/0006_%d.mob", Chara_GetSlot(actor->id), actor->variant);
        else
            sprintf(path, "chr/%s/0006.mob", Chara_GetSlot(actor->id));
        CharaData_Find(actor->id);
        int pak = (int)MotionPak_Load(path, 0);
        MotionSet_SetPak(actor->motionSet, 5, pak);
    }
    SkipStringAt(script, 1);
}

FORCE_INLINE void ReleaseEventMotions(Script *script)
{
    Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
    if (actor) {
        MotionPak *pak = (MotionPak *)actor->motionSet->paks[5];
        if (pak) {
            MotionPak_Release(pak);
            actor->motionSet->paks[5] = 0;
        }
    }
    SkipStringAt(script, 1);
}

FORCE_INLINE void LoadEventPortrait(Script *script)
{
    Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
    if (actor)
        Portrait_LoadEvent(actor->id, 0, actor->variant);
    SkipStringAt(script, 1);
}

FORCE_INLINE void FreeEventPortrait(Script *script)
{
    Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
    if (actor)
        Portrait_FreeEvent(actor->id);
    SkipStringAt(script, 1);
}

FORCE_INLINE void SetScreenShift(Script *script)
{
    int *pc = script->pc;
    int on = pc[1];
    int strength = pc[2];
    int alpha = pc[3];
    g_GameState.screenParams[7] = on;
    g_GameState.screenParams[8] = strength;
    g_GameState.screenParams[9] = alpha;
    script->pc += 4;
}

FORCE_INLINE void SetScreenZoom(Script *script)
{
    int *pc = script->pc;
    int on = pc[1];
    float zoom = ((float *)pc)[2];
    int alpha = pc[3];
    g_GameState.screenParams[4] = on;
    g_GameState.screenParams[5] = (int)zoom;
    g_GameState.screenParams[6] = alpha;
    script->pc += 4;
}

FORCE_INLINE void SetBloom(Script *script)
{
    int *pc = script->pc;
    int on = pc[1];
    int brightness = pc[2];
    int smoothing = pc[3];
    int alpha = pc[4];
    g_GameState.screenParams[0] = on;
    g_GameState.screenParams[1] = brightness;
    g_GameState.screenParams[2] = smoothing;
    g_GameState.screenParams[3] = alpha;
    script->pc += 5;
}

FORCE_INLINE void ShowCharaEffects(Script *script, int visible)
{
    int ids[3];
    int i, j;
    int on = visible;
    ids[0] = 0x11F4000;
    ids[1] = 0x11F4001;
    ids[2] = 0x11F4002;
    for (i = 0; i < 3; i++) {
        for (j = 0;; j++) {
            Effect *effect;
            if (j >= FieldEffect_CountById(ids[i]))
                break;
            effect = FieldEffect_GetById(ids[i], j);
            if (effect)
                effect->flags = (effect->flags & ~EFFECT_VISIBLE) | (on << 10);
        }
    }
    script->pc += 1;
}

FORCE_INLINE void SetActorAssetFlag8(Script *script)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            if (node->actor)
                node->actor->assetFlags |= ACTOR_ASSET_KEEP_EVENT_MOTION;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void PlayCameraAt(
    Event *event, Actor *actor, int camera, Vec3A &position, Vec3A &direction, Vec3A &forward)
{
    Actor_GetPos(actor, &position);
    MatrixRows *rows = (MatrixRows *)&actor->model.matrix;
    float x = rows->forward.x;
    float y = rows->forward.y;
    float z = rows->forward.z;
    direction.x = x;
    direction.y = y;
    direction.z = z;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    Event_PlayCameraAt(event, camera, (Vec3W *)&position, Vec3_YawDiff(&forward, &direction));
}

int *ScriptOp_Event(Script *script)
{
    Event *event;
    int v;
    int id;
    int *name;
    char path[256];
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_Setup(script->pc[1]);
        script->pc += 2;
        break;
    case 1:
        if (Event_Get())
            return 0;
        script->pc += 1;
        break;
    case 2:
        event = (Event *)Event_Get();
        if (event) {
            Event_LoadPak(event, script->pc + 1);
            Event_SetActive(1);
        }
        {
            int size;
            script->pc = AFTER_STRING(script->pc, size = strlen(script->str + 4) + 1, 1);
        }
        break;
    case 3:
        event = (Event *)Event_Get();
        if (!event)
            break;
        switch (event->state) {
        case EVENT_REQUESTED:
        case EVENT_LOADING:
            return 0;
        case EVENT_RUNNING:
            script->pc += 1;
            break;
        }
        break;
    case 4:
        event = (Event *)Event_Get();
        if (event)
            Event_PlayModels(event);
        script->pc += 1;
        break;
    case 5:
        event = (Event *)Event_Get();
        if (event && !Event_AreModelsDone(event))
            return 0;
        script->pc += 1;
        break;
    case 6:
        event = (Event *)Event_Get();
        if (event)
            Event_ReleaseModels(event);
        script->pc += 1;
        break;
    case 7:
        v = script->pc[2];
        event = (Event *)Event_Get();
        if (event)
            Event_PlayCamera(event, v);
        script->pc += 3;
        break;
    case 8:
        LoadEventMotions(script, path);
        break;
    case 9:
        ReleaseEventMotions(script);
        break;
    case 10:
        v = script->pc[2];
        event = (Event *)Event_Get();
        if (event)
            Event_ShowPicture(event, v);
        script->pc += 3;
        break;
    case 11:
        v = script->pc[2];
        event = (Event *)Event_Get();
        if (event)
            Event_HidePicture(event, v);
        script->pc += 3;
        break;
    case 12:
        LoadEventPortrait(script);
        break;
    case 13:
        FreeEventPortrait(script);
        break;
    case 14:
        Event_Get();
        script->pc += 1;
        break;
    case 15:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_FormatPakName(event, v);
        script->pc += 2;
        break;
    case 16:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_RequestCharaPak(event, v, 0, -1, 0);
        script->pc += 2;
        break;
    case 17:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_RequestSakuraPak(event, v);
        script->pc += 2;
        break;
    case 18: {
        int camera = script->pc[1];
        script->pc += 2;
        Actor *actor = Actor_FindByName((const char *)script->pc);
        event = (Event *)Event_Get();
        if (event && actor) {
            Vec3A position;
            Vec3A direction;
            Vec3A forward;
            PlayCameraAt(event, actor, camera, position, direction, forward);
        }
        // Measured from the second word of the name: right only for four characters or more.
        SkipStringAt(script, 1);
        break;
    }
    case 19:
        SetScreenShift(script);
        break;
    case 20:
        SetScreenZoom(script);
        break;
    case 21:
        SetBloom(script);
        break;
    case 22:
        event = (Event *)Event_Get();
        if (event)
            Event_DisableActors(event);
        script->pc += 1;
        break;
    case 23: {
        name = script->pc + 1;
        int size;
        script->pc += STRING_WORDS(size = strlen((const char *)name) + 1);
        int group = script->pc[1];
        id = Chara_FindIdByName((const char *)name);
        event = (Event *)Event_Get();
        if (event)
            Event_AddActor(event, id, group);
        script->pc += 2;
        break;
    }
    case 24:
        ActorMgr_ClearEventMotions();
        script->pc += 1;
        break;
    case 25:
        ShowCharaEffects(script, 0);
        break;
    case 26:
        ShowCharaEffects(script, 1);
        break;
    case 27:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_RequestServantExPak(event, v);
        script->pc += 2;
        break;
    case 28:
        event = (Event *)Event_Get();
        if (!event)
            break;
        switch (event->state) {
        case EVENT_REQUESTED:
        case EVENT_LOADING:
            return 0;
        case EVENT_RUNNING:
            script->pc += 1;
            break;
        }
        break;
    case 29:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_ReloadServant(event, v);
        script->pc += 2;
        break;
    case 30:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_ReloadServantEx(event, v);
        script->pc += 2;
        break;
    case 31:
        event = (Event *)Event_Get();
        if (event) {
            if (!Event_LoadMapTextures((int *)event))
                return 0;
            script->pc += 1;
        } else {
            script->pc += 1;
        }
        break;
    case 32:
        v = script->pc[2];
        event = (Event *)Event_Get();
        if (event)
            Event_SetPictureNegatePriority((int *)event, v);
        script->pc += 3;
        break;
    case 33:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_RequestPlayerPak(event, v);
        script->pc += 2;
        break;
    case 34:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event)
            Event_RequestServantPak(event, v);
        script->pc += 2;
        break;
    case 35:
        event = (Event *)Event_Get();
        if (event)
            Event_SetKeepActorsVisible(event, 1);
        script->pc += 1;
        break;
    case 36:
        v = script->pc[1];
        if (Event_Get())
            SetCamAnimLoop(v != 0);
        script->pc += 2;
        break;
    case 37:
        v = script->pc[1];
        event = (Event *)Event_Get();
        if (event) {
            if (v == 0)
                Event_ShowActors((int *)event);
            else
                Event_HideActors((int)event);
        }
        script->pc += 2;
        break;
    case 38:
        event = (Event *)Event_Get();
        if (event)
            Event_SetReplaceNextPak(event);
        script->pc += 1;
        break;
    case 39:
        SetActorAssetFlag8(script);
        break;
    }
    return script->pc;
}
