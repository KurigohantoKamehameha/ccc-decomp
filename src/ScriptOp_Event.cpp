#include "game/dlist.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/motion_set.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/game_camera.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/libc_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/portrait_funcs.h"
#include "game/script_op_funcs.h"
#include "game/vec3_funcs.h"

struct GameCameraView : GameCamera {
    void Set561(bool v) { camAnimLoop = v; }
};

typedef struct Obj
{
    char p[0x20];
    Vec3A pos;
} Obj;

typedef struct Anim
{
    char p[0x14];
    int eventPak;
} Anim;

typedef struct Item {
    char p[0x20];
    unsigned int assetFlags;
} Item;

typedef struct List
{
    DListNode head;
    char rest[0x1C10 - 0xC];
} List;

typedef struct ActorMgr
{
    char p[0x91C];
    List lists[4];
} ActorMgr;

extern "C" ActorMgr g_ActorMgr;
extern "C" GameCameraView *g_Camera;

extern "C" GameState g_GameState;
extern "C" char D_08A1F270[1], D_08A1F284[1];
extern "C" char *Chara_GetSlot(int a);
extern "C" int MotionPak_Load(char *b, int a);
#define SKIP_STR1()                                                                                                    \
    do {                                                                                                               \
        int n_;                                                                                                        \
        s->pc =                                                                                                        \
            (int *)((char *)s->pc + (((((n_ = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));   \
    } while (0)

int *ScriptOp_Event(Script *s)
{
    int *e;
    int *pc;
    int v;
    int id;
    int *name;
    char buf[256];
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_Setup(s->pc[1]);
        s->pc += 2;
        break;
    case 1:
        if (Event_Get())
            return 0;
        s->pc += 1;
        break;
    case 2:
        e = (int *)Event_Get();
        if (e) {
            Event_LoadPak((Event *)e, s->pc + 1);
            Event_SetActive(1);
        }
        {
            int n;
            s->pc =
                (int *)((char *)s->pc + (((((n = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 3:
        e = (int *)Event_Get();
        if (!e)
            break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->pc += 1;
            break;
        }
        break;
    case 4:
        e = (int *)Event_Get();
        if (e)
            Event_PlayModels(e);
        s->pc += 1;
        break;
    case 5:
        e = (int *)Event_Get();
        if (e) {
            if (!Event_AreModelsDone(e))
                return 0;
        }
        s->pc += 1;
        break;
    case 6:
        e = (int *)Event_Get();
        if (e)
            Event_ReleaseModels(e);
        s->pc += 1;
        break;
    case 7: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_PlayCamera((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 8: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a) {
            memset(buf, 0, 0xFF);
            if (a->variant >= 0)
                sprintf(buf, D_08A1F270, Chara_GetSlot(a->id), a->variant);
            else
                sprintf(buf, D_08A1F284, Chara_GetSlot(a->id));
            CharaData_Find(a->id);
            {
                int h = MotionPak_Load(buf, 0);
                MotionSet_SetPak(((MotionSet *)a->motionSet), 5, h);
            }
        }
        SKIP_STR1();
        break;
    }
    case 9: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a) {
            int x = ((Anim *)((MotionSet *)a->motionSet)->paks)->eventPak;
            if (x) {
                MotionPak_Release((MotionPak *)x);
                ((Anim *)((MotionSet *)a->motionSet)->paks)->eventPak = 0;
            }
        }
        SKIP_STR1();
        break;
    }
    case 10: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_ShowPicture((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 11: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_HidePicture((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 12: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a)
            Portrait_LoadEvent(a->id, 0, a->variant);
        SKIP_STR1();
        break;
    }
    case 13: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a)
            Portrait_FreeEvent(a->id);
        SKIP_STR1();
        break;
    }
    case 14:
        Event_Get();
        s->pc += 1;
        break;
    case 15: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_FormatPakName((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 16: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestCharaPak((Event *)e, v, 0, -1, 0);
        s->pc += 2;
        break;
    }
    case 17: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestSakuraPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 18: {
        int v = s->pc[1];
        s->pc += 2;
        Actor *a = Actor_FindByName((const char *)s->pc);
        e = (int *)Event_Get();
        if (e) {
            if (a) {
                Vec3A pos;
                Vec3A dir;
                Vec3A fwd;
                Actor_GetPos(a, &pos);
                {
                    Obj *o = ((Obj *)&a->model.matrix);
                    float x = o->pos.x;
                    float y = o->pos.y;
                    float z = o->pos.z;
                    dir.x = x;
                    dir.y = y;
                    dir.z = z;
                }
                fwd.x = 0.0f;
                fwd.y = 0.0f;
                fwd.z = 1.0f;
                Event_PlayCameraAt((Event *)e, v, (Vec3W *)&pos, Vec3_YawDiff(&fwd, &dir));
            }
        }
        SKIP_STR1();
        break;
    }
    case 19: {
        int *p = s->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        g_GameState.screenParams[7] = x;
        g_GameState.screenParams[8] = y;
        g_GameState.screenParams[9] = z;
    }
        s->pc += 4;
        break;
    case 20: {
        int *p = s->pc;
        int x = p[1];
        float y = ((float *)p)[2];
        int z = p[3];
        g_GameState.screenParams[4] = x;
        g_GameState.screenParams[5] = (int)y;
        g_GameState.screenParams[6] = z;
    }
        s->pc += 4;
        break;
    case 21: {
        int *p = s->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        int w = p[4];
        g_GameState.screenParams[0] = x;
        g_GameState.screenParams[1] = y;
        g_GameState.screenParams[2] = z;
        g_GameState.screenParams[3] = w;
    }
        s->pc += 5;
        break;
    case 22:
        e = (int *)Event_Get();
        if (e)
            Event_DisableActors((Event *)e);
        s->pc += 1;
        break;
    case 23: {
        name = s->pc + 1;
        int n;
        s->pc += (((n = strlen((const char *)name) + 1) + 3) & ~3) / 4;
        int v = s->pc[1];
        id = Chara_FindIdByName((const char *)name);
        e = (int *)Event_Get();
        if (e)
            Event_AddActor((Event *)e, id, v);
        s->pc += 2;
        break;
    }
    case 24:
        ActorMgr_ClearEventMotions();
        s->pc += 1;
        break;
    case 25: {
        int ids[3];
        int i, j;
        int on = 0;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0;; j++) {
                Effect *m;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                m = (Effect *)FieldEffect_GetById(ids[i], j);
                if (m)
                    m->flags = (m->flags & ~0x400) | (on << 10);
            }
        }
        s->pc += 1;
        break;
    }
    case 26: {
        int ids[3];
        int i, j;
        int on = 1;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0;; j++) {
                Effect *m;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                m = (Effect *)FieldEffect_GetById(ids[i], j);
                if (m)
                    m->flags = (m->flags & ~0x400) | (on << 10);
            }
        }
        s->pc += 1;
        break;
    }
    case 27: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestServantExPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 28:
        e = (int *)Event_Get();
        if (!e)
            break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->pc += 1;
            break;
        }
        break;
    case 29: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_ReloadServant((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 30: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_ReloadServantEx((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 31:
        e = (int *)Event_Get();
        if (e) {
            if (!Event_LoadMapTextures(e))
                return 0;
            s->pc += 1;
        } else {
            s->pc += 1;
        }
        break;
    case 32: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_SetPictureNegatePriority(e, v);
        s->pc += 3;
        break;
    }
    case 33: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestPlayerPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 34: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestServantPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 35:
        e = (int *)Event_Get();
        if (e)
            Event_SetKeepActorsVisible((Event *)e, 1);
        s->pc += 1;
        break;
    case 36: {
        v = s->pc[1];
        if (Event_Get())
            g_Camera->Set561(v != 0);
        s->pc += 2;
        break;
    }
    case 37: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e) {
            if (v == 0)
                Event_ShowActors(e);
            else
                Event_HideActors((int)e);
        }
        s->pc += 2;
        break;
    }
    case 38:
        e = (int *)Event_Get();
        if (e)
            Event_SetReplaceNextPak((Event *)e);
        s->pc += 1;
        break;
    case 39: {
        int i;
        for (i = 0; i < 4; i++) {
            DListNode *h = &g_ActorMgr.lists[i].head;
            DListNode *n;
            for (n = h->next; n != h; n = n->next) {
                if (n->data)
                    ((Item *)n->data)->assetFlags |= 8;
            }
        }
        s->pc += 1;
        break;
    }
    }
    return s->pc;
}
