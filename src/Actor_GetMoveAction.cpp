#include "game/actor.h"
#include "game/game_camera.h"
#include "game/pad.h"
#include "game/vec_copy.h"

extern "C" GameCamera *g_Camera;

extern "C" {
extern void *g_Sound;
int Event_IsActive(void);
int Flag_Get(int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
float Motion_GetLength(void *);
double fabs(double);
extern const double D_089AF428;
}

extern "C" float Actor_GetStickTurn(Actor *, int *);
inline float GetTimeLeft(const Actor *actor)
{
    if (!actor->model.motion)
        return 0.0f;
    if (!(actor->model.frame < Motion_GetLength(actor->model.motion)))
        return 0.0f;
    return Motion_GetLength(actor->model.motion) - actor->model.frame;
}

inline bool IsPressed(const PadButton &button) { return button.pressed == 0; }
inline void PlaySe(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int GetWalkOrRun(Actor *actor)
{
    Pos2 stick;
    stick.x = actor->stickX;
    stick.y = actor->stickY;
    int action = 1;
    if ((actor->buttons[0] & 0xF) || !(stick.x * stick.x + stick.y * stick.y < 0.9f * 0.9f))
        action = 2;
    return action;
}

extern "C" int Actor_GetMoveAction(Actor *actor)
{
    int action = -1;
    if (!(actor->stateFlags & ACTOR_STATE_FREE))
        return -1;
    if (actor->stateFlags & 6)
        return -1;
    if (actor->flags & ACTOR_DEFEATED)
        return 0x11;
    if (Event_IsActive())
        return 0;
    if (actor->kind == 0) {
        if (IsPressed(g_Pad.btn[10])) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                actor->stateFlags |= ACTOR_STATE_BUSY;
                action = 0x18;
                if (actor->action != 0x18)
                    PlaySe(0x33, false);
            }
        } else if (actor->action == 0x18) {
            bool done = false;
            if (GetTimeLeft(actor) <= 22.0f)
                done = true;
            if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
                if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & ACTOR_STATE_NO_STEERING) && g_Camera->modeFrames >= 4) {
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
                if (done)
                    action = GetWalkOrRun(actor);
            }
        } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
                if (g_Camera->modeFrames >= 4) {
                    action = 3;
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
            } else
                action = GetWalkOrRun(actor);
        } else
            action = 0;
    } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
        if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 && !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
            if (g_Camera->modeFrames >= 4) {
                action = 3;
                actor->stateFlags |= ACTOR_STATE_BUSY;
                actor->stateFlags &= ~ACTOR_STATE_FREE;
            }
        } else
            action = GetWalkOrRun(actor);
    } else
        action = 0;
    return action;
}
