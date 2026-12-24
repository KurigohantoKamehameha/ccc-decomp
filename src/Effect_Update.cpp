#include "game/effect.h"
#include "game/effect_track.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_track_pool_funcs.h"

extern "C" {
int EffectTrack_Update(struct EffectTrack *, unsigned int, int, float);

void Effect_Update(Effect *o, float dt)
{
    if (o->updateCallback && !(o->callbackFlags & 1)) {
        if (!(*(int (**)(Effect *, void *))&o->updateCallback)(o, o->updateArg))
            return;
    }
    if (o->trackCount && !(o->flags & 0x2000)) {
        int active = 0;
        int i;
        dt = o->timeScale * dt;
        Effect_UpdateFlags(o);
        Effect_UpdateMatrix(o);
        if (o->lights) {
            ((char *)o->lights)[0xEC] = 0;
        }
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(o);
        for (i = 0; i < 0x20; i++) {
            struct EffectTrack *c = (EffectTrack *)EffectTrackPool_Get(o->trackIds[i]);
            if (c) {
                if (o->flags & 0x200) {
                    c->flags |= 4;
                }
                if (EffectTrack_Update(c, (unsigned int)o->time, (int)o->data, dt)) {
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
    if (o->updateCallback && (o->callbackFlags & 1)) {
        (*(int (**)(Effect *, void *))&o->updateCallback)(o, o->updateArg);
    }
}
}
