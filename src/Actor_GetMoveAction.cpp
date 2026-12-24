#include "game/actor.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;

struct Pad { char p[0x5C]; int pressed10; bool Off() const { return pressed10 == 0; } };
extern "C" { extern Pad g_Pad; extern void *g_Sound; int Event_IsActive(void); int Flag_Get(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); float Motion_GetLength(void *); double fabs(double); extern const double D_089AF428; }
struct V2 { float x, y; float Sq() const { return x * x + y * y; } } __attribute__((aligned(16)));

extern "C" float Actor_GetStickTurn(Actor *, int *);
inline float Left(const Actor *a) { if (!a->resource.motion) return 0.0f; if (!(a->resource.frame < Motion_GetLength(a->resource.motion))) return 0.0f; return Motion_GetLength(a->resource.motion) - a->resource.frame; }
inline void PlaySe(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Step(Actor *a) { V2 d; d.x = a->stickX; d.y = a->stickY; int r = 1; if ((a->buttons[0] & 0xF) || !(d.x * d.x + d.y * d.y < 0.9f * 0.9f)) r = 2; return r; }
extern "C" int Actor_GetMoveAction(Actor *actor)
{
    int r = -1;
    if (!(actor->stateFlags & 1))
        return -1;
    if (actor->stateFlags & 6)
        return -1;
    if (actor->flags & 0x80)
        return 0x11;
    if (Event_IsActive())
        return 0;
    if (actor->kind == 0) {
        if (g_Pad.Off()) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                actor->stateFlags |= 2;
                r = 0x18;
                if (actor->action != 0x18)
                    PlaySe(0x33, false);
            }
        } else if (actor->action == 0x18) {
            bool done = false;
            if (Left(actor) <= 22.0f)
                done = true;
            if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
                if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & 0x2000) && g_Camera->modeFrames >= 4) {
                    actor->stateFlags |= 2;
                    actor->stateFlags &= ~1;
                }
                if (done)
                    r = Step(actor);
            }
        } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & 0x2000)) {
                if (g_Camera->modeFrames >= 4) {
                    r = 3;
                    actor->stateFlags |= 2;
                    actor->stateFlags &= ~1;
                }
            } else
                r = Step(actor);
        } else
            r = 0;
    } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
        if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & 0x2000)) {
            if (g_Camera->modeFrames >= 4) {
                r = 3;
                actor->stateFlags |= 2;
                actor->stateFlags &= ~1;
            }
        } else
            r = Step(actor);
    } else
        r = 0;
    return r;
}
