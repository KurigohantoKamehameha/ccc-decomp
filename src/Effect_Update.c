#include "game/effect_track.h"

struct Sub { char pad[0xEC]; char fEC; };
struct Obj {
    int f00;
    char pad04[8];
    float f0C;
    char pad10[0x80];
    short f90;
    short f92[32];
    unsigned char fD2;
    char padD3[5];
    struct Sub *fD8;
    int (*cb)(struct Obj *, void *);
    int fE0;
    void *fE4;
    char padE8[0xE];
    unsigned short fF6;
    char padF8[0xC];
    float f104;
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
    if (o->cb && !(o->fF6 & 1)) {
        if (!o->cb(o, o->fE4)) return;
    }
    if (o->fD2 && !(o->f90 & 0x2000)) {
        int active = 0;
        int i;
        dt = o->f104 * dt;
        Effect_UpdateFlags(o);
        Effect_UpdateMatrix(o);
        if (o->fD8) {
            o->fD8->fEC = 0;
        }
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(o);
        for (i = 0; i < 0x20; i++) {
            struct EffectTrack *c = EffectTrackPool_Get(o->f92[i]);
            if (c) {
                if (o->f90 & 0x200) {
                    c->flags |= 4;
                }
                if (EffectTrack_Update(c, (unsigned int)o->f0C, o->f00, dt)) {
                    active++;
                }
            }
        }
        if (!active) {
            if (o->f90 & 0x100) {
                Effect_Delete(o);
                return;
            }
            Effect_FreeTracks(o);
        }
        o->f0C += dt;
    }
    if (o->cb && (o->fF6 & 1)) {
        o->cb(o, o->fE4);
    }
}
