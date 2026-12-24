#include "game/effect_track.h"

struct Sub { char pad[0xEC]; char fEC; };
struct Obj {
    int data;
    char pad04[8];
    float time;
    char pad10[0x80];
    short flags;
    short trackIds[32];
    unsigned char trackCount;
    char padD3[5];
    struct Sub *camera;
    int (*cb)(struct Obj *, void *);
    int drawCallback;
    void *updateArg;
    char padE8[0xE];
    unsigned short callbackFlags;
    char padF8[0xC];
    float timeScale;
};

void Effect_UpdateFlags(struct Obj *);
void Effect_UpdateMatrix(struct Obj *);
void EffectContext_UpdateFrustum(void);
void EffectContext_BeginUpdate(struct Obj *);
struct EffectTrack *EffectTrackPool_Get(short);
int EffectTrack_Update(struct EffectTrack *, unsigned int, int, float);
void Effect_FreeTracks(struct Obj *);
void Effect_Delete(struct Obj *);
void Effect_Update(struct Obj *o, float dt) {
    if (o->cb && !(o->callbackFlags & 1)) {
        if (!o->cb(o, o->updateArg)) return;
    }
    if (o->trackCount && !(o->flags & 0x2000)) {
        int active = 0;
        int i;
        dt = o->timeScale * dt;
        Effect_UpdateFlags(o);
        Effect_UpdateMatrix(o);
        if (o->camera) {
            o->camera->fEC = 0;
        }
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(o);
        for (i = 0; i < 0x20; i++) {
            struct EffectTrack *c = EffectTrackPool_Get(o->trackIds[i]);
            if (c) {
                if (o->flags & 0x200) {
                    c->flags |= 4;
                }
                if (EffectTrack_Update(c, (unsigned int)o->time, o->data, dt)) {
                    active++;
                }
            }
        }
        if (!active) {
            if (o->flags & 0x100) {
                Effect_Delete(o);
                return;
            }
            Effect_FreeTracks(o);
        }
        o->time += dt;
    }
    if (o->cb && (o->callbackFlags & 1)) {
        o->cb(o, o->updateArg);
    }
}
