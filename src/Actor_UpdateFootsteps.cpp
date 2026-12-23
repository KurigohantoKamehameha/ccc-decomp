#include "game/vec.h"
#include "game/actor.h"
struct Mat { Vec4A r[4]; };

extern "C" {
void Actor_PruneStepEffects(Actor *, int); int BgField_Get(void); int BgField_IsHidden(int); void Actor_GetPos(Actor *, Vec4A *); int Flag_Get(int); float Motion_GetLength(void *);
void Model_GetWorldMatrixById(void *, int, Mat *); void Actor_SpawnFootprints(Actor *, int, int); void Actor_PlayFootstep(Actor *, int);
}
inline float Length(void *m) { return Motion_GetLength(m); }
inline float Left(const Actor *a) { if (!a->resource.motion) return 0.0f; if (!(a->resource.frame < Length(a->resource.motion))) return 0.0f; return Length(a->resource.motion) - a->resource.frame; }
extern "C" void Actor_UpdateFootsteps(Actor *a, int arg)
{
    int argValue = arg;
    Vec4A spos;
    Mat m;
    int step = 0;
    Actor_PruneStepEffects(a, argValue);
    if (0x10000 & a->stateFlags)
        return;
    float lim, h;
    float value;
    int field = BgField_Get();
    if (field && BgField_IsHidden(field))
        return;
    Actor_GetPos(a, &spos);
    if (Flag_Get(0x60)) {
        if (((int *)a->model) && (a->action == 1 || a->action == 2) && (*((int *)a->model) & 2))
            step = 1;
    } else {
        if (a->id == 0x9B) {
            if (((int *)a->model) && a->f1BD0 == 3 && Left(a) == 0.0f)
                step = 1;
        } else if (a->id == 0x23) {
            if (((int *)a->model) && a->f1BD0 == 0x13A && Left(a) == 0.0f)
                step = 1;
        }
        if (!step) {
            Model_GetWorldMatrixById(((char *)&a->resource), 0x10, &m);
            int x400000 = a->stateFlags & 0x400000;
            h = __builtin_allegrex_abs_s(spos.y - (3 + m.r)->y + a->fA90);
            if (!(x400000)) {
                lim = 0.05f;
                float next = h;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = (a->id == 0) ? 0.003f : 0.0125f;
                if (next > lim)
                    a->stateFlags |= 0x400000;
            } else {
                float temp = h;
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (a->id == 0) ? 0.003f : 0.005f;
                if (lim > temp) {
                    a->stateFlags &= ~0x400000;
                    step = 1;
                }
            }
            Model_GetWorldMatrixById(((char *)&a->resource), 0x13, &m);
            h = __builtin_allegrex_abs_s(spos.y - m.r[3].y + a->fA90);
            if (!(0x800000 & a->stateFlags)) {
                lim = 0.05f;
                if (Flag_Get(0x62))
                    lim = 0.025f;
                else if (Flag_Get(0x7E))
                    lim = ((!(a->id)) ? 0.006f : 0.0125f);
                value = h;
                if (value > lim)
                    a->stateFlags |= 0x800000;
            } else {
                lim = 0.025f;
                if (Flag_Get(0x62))
                    lim = 0.0125f;
                else if (Flag_Get(0x7E))
                    lim = (a->id == 0) ? 0.003f : 0.005f;
                float local = h;
                if (lim > local) {
                    a->stateFlags &= ~0x800000;
                    step = 1;
                }
            }
        }
        Actor_SpawnFootprints(a, argValue, step);
    }
    Actor_PlayFootstep(a, step);
}
