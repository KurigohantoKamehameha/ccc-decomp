#include "game/actor.h"

struct Cam { char p[0x3D8]; int f3D8; };
struct Pad { char p[0x5C]; int f5C; bool Off() const { return f5C == 0; } };
extern "C" { extern Pad g_Pad; extern Cam *g_Camera; extern void *g_Sound; int Event_IsActive(void); int Flag_Get(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); float Motion_GetLength(void *); double fabs(double); extern const double D_089AF428; }
struct V2 { float x, y; float Sq() const { return x * x + y * y; } } __attribute__((aligned(16)));

extern "C" float Actor_GetStickTurn(Actor *, int *);
inline float Left(const Actor *a) { if (!a->resource.motion) return 0.0f; if (!(a->resource.frame < Motion_GetLength(a->resource.motion))) return 0.0f; return Motion_GetLength(a->resource.motion) - a->resource.frame; }
inline void PlaySe(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Step(Actor *a) { V2 d; d.x = a->stickX; d.y = a->stickY; int r = 1; if ((a->buttons[0] & 0xF) || !(d.x * d.x + d.y * d.y < 0.9f * 0.9f)) r = 2; return r; }
extern "C" int Actor_GetMoveAction(Actor *a)
{
    int r = -1;
    if (!(a->stateFlags & 1))
        return -1;
    if (a->stateFlags & 6)
        return -1;
    if (a->flags & 0x80)
        return 0x11;
    if (Event_IsActive())
        return 0;
    if (a->kind == 0) {
        if (g_Pad.Off()) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                a->stateFlags |= 2;
                r = 0x18;
                if (a->action != 0x18)
                    PlaySe(0x33, false);
            }
        } else if (a->action == 0x18) {
            bool done = false;
            if (Left(a) <= 22.0f)
                done = true;
            if ((a->buttons[0] & 0xF) || a->stickX != 0.0f || a->stickY != 0.0f) {
                if (fabs(Actor_GetStickTurn(a, 0) * 57.29578f) > D_089AF428 && !(a->stateFlags & 0x2000) && g_Camera->f3D8 >= 4) {
                    a->stateFlags |= 2;
                    a->stateFlags &= ~1;
                }
                if (done)
                    r = Step(a);
            }
        } else if ((a->buttons[0] & 0xF) || a->stickX != 0.0f || a->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(a, 0) * 57.29578f) > D_089AF428 && !(a->stateFlags & 0x2000)) {
                if (g_Camera->f3D8 >= 4) {
                    r = 3;
                    a->stateFlags |= 2;
                    a->stateFlags &= ~1;
                }
            } else
                r = Step(a);
        } else
            r = 0;
    } else if ((a->buttons[0] & 0xF) || a->stickX != 0.0f || a->stickY != 0.0f) {
        if (fabs(Actor_GetStickTurn(a, 0) * 57.29578f) > D_089AF428 && !(a->stateFlags & 0x2000)) {
            if (g_Camera->f3D8 >= 4) {
                r = 3;
                a->stateFlags |= 2;
                a->stateFlags &= ~1;
            }
        } else
            r = Step(a);
    } else
        r = 0;
    return r;
}
