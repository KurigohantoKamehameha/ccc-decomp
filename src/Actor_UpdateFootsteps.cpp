#include "game/vec.h"
#include "game/actor.h"
struct Mat { Vec4A r[4]; };

extern "C" {
void Actor_PruneStepEffects(Actor *, int); int BgField_Get(void); int BgField_IsHidden(int); void Actor_GetPos(Actor *, Vec4A *); int Flag_Get(int); float Motion_GetLength(void *);
void Model_GetWorldMatrixById(void *, int, Mat *); void Actor_SpawnFootprints(Actor *, int, int); void Actor_PlayFootstep(Actor *, int);
}
inline float Length(void *m) { return Motion_GetLength(m); }
inline float Left(const Actor *a) { if (!a->resource.motion) return 0.0f; if (!(a->resource.frame < Length(a->resource.motion))) return 0.0f; return Length(a->resource.motion) - a->resource.frame; }
extern "C" void Actor_UpdateFootsteps(Actor *actor, int arg)
{
    int argValue = arg;
    Vec4A spos;
    Mat m;
    int step = 0;
    Actor_PruneStepEffects(actor, argValue);
    if (0x10000 & actor->stateFlags)
        return;
    float lim, h;
    float value;
    int field = BgField_Get();
    if (field && BgField_IsHidden(field))
        return;
    Actor_GetPos(actor, &spos);
    if (Flag_Get(0x60)) {
        if (((int *)actor->motionSet) && (actor->action == 1 || actor->action == 2) && (*((int *)actor->motionSet) & 2))
            step = 1;
    } else {
        if (actor->id == 0x9B) {
            if (((int *)actor->motionSet) && actor->scriptMotion == 3 && Left(actor) == 0.0f)
                step = 1;
        } else if (actor->id == 0x23) {
            if (((int *)actor->motionSet) && actor->scriptMotion == 0x13A && Left(actor) == 0.0f)
                step = 1;
        }
        if (!step) {
            Model_GetWorldMatrixById(((char *)&actor->resource), 0x10, &m);
            int x400000 = actor->stateFlags & 0x400000;
            h = __builtin_allegrex_abs_s(spos.y - (3 + m.r)->y + actor->footRestHeight);
            if (!(x400000)) {
                lim = 0.05f;
                float next = h;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = (actor->id == 0) ? 0.003f : 0.0125f;
                if (next > lim)
                    actor->stateFlags |= 0x400000;
            } else {
                float temp = h;
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (actor->id == 0) ? 0.003f : 0.005f;
                if (lim > temp) {
                    actor->stateFlags &= ~0x400000;
                    step = 1;
                }
            }
            Model_GetWorldMatrixById(((char *)&actor->resource), 0x13, &m);
            h = __builtin_allegrex_abs_s(spos.y - m.r[3].y + actor->footRestHeight);
            if (!(0x800000 & actor->stateFlags)) {
                lim = 0.05f;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = ((!(actor->id)) ? 0.006f : 0.0125f);
                value = h;
                if (value > lim)
                    actor->stateFlags |= 0x800000;
            } else {
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (actor->id == 0) ? 0.003f : 0.005f;
                float local = h;
                if (lim > local) {
                    actor->stateFlags &= ~0x800000;
                    step = 1;
                }
            }
        }
        Actor_SpawnFootprints(actor, argValue, step);
    }
    Actor_PlayFootstep(actor, step);
}
