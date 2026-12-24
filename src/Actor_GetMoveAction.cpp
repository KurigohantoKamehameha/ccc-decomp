#include "game/actor_funcs.h"
#include "game/game_camera.h"
#include "game/pad.h"
#include "game/vec_copy.h"
#include "game/actor_actions.h"
#include "game/event_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/motion_funcs.h"
#include "game/sound_funcs.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"

extern "C" {
extern const double D_089AF428;
}

inline float GetTimeLeft(const Actor *actor)
{
    if (!actor->model.motion)
        return 0.0f;
    if (!(actor->model.frame < Motion_GetLength((Motion *)actor->model.motion)))
        return 0.0f;
    return Motion_GetLength((Motion *)actor->model.motion) - actor->model.frame;
}

inline bool IsPressed(const PadButton &button)
{
    return button.pressed == 0;
}

inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline int GetWalkOrRun(Actor *actor)
{
    Pos2 stick;
    stick.x = actor->stickX;
    stick.y = actor->stickY;
    int action = ACTION_WALK;
    if ((actor->buttons[0] & 0xF) || !(stick.x * stick.x + stick.y * stick.y < 0.9f * 0.9f))
        action = ACTION_RUN;
    return action;
}

int Actor_GetMoveAction(Actor *actor)
{
    int action = ACTION_NONE;
    if (!(actor->stateFlags & ACTOR_STATE_FREE))
        return ACTION_NONE;
    if (actor->stateFlags & 6)
        return ACTION_NONE;
    if (actor->flags & ACTOR_DEFEATED)
        return ACTION_DEFEATED;
    if (Event_IsActive())
        return ACTION_IDLE;
    if (actor->kind == 0) {
        if (IsPressed(g_Pad.btn[10])) {
            if (!Flag_Get(0x60) && !Flag_Get(0x62) && !Flag_Get(0x7E) && !Flag_Get(0x45)) {
                actor->stateFlags |= ACTOR_STATE_BUSY;
                action = ACTION_PLAYER_BUTTON;
                if (actor->action != ACTION_PLAYER_BUTTON)
                    PlaySe(0x33, false);
            }
        } else if (actor->action == ACTION_PLAYER_BUTTON) {
            bool done = false;
            if (GetTimeLeft(actor) <= 22.0f)
                done = true;
            if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
                if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 &&
                    !(actor->stateFlags & ACTOR_STATE_NO_STEERING) && g_Camera->modeFrames >= 4) {
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
                if (done)
                    action = GetWalkOrRun(actor);
            }
        } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
            if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 &&
                !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
                if (g_Camera->modeFrames >= 4) {
                    action = ACTION_TURN;
                    actor->stateFlags |= ACTOR_STATE_BUSY;
                    actor->stateFlags &= ~ACTOR_STATE_FREE;
                }
            } else
                action = GetWalkOrRun(actor);
        } else
            action = ACTION_IDLE;
    } else if ((actor->buttons[0] & 0xF) || actor->stickX != 0.0f || actor->stickY != 0.0f) {
        if (fabs(Actor_GetStickTurn(actor, 0) * 57.29578f) > D_089AF428 &&
            !(actor->stateFlags & ACTOR_STATE_NO_STEERING)) {
            if (g_Camera->modeFrames >= 4) {
                action = ACTION_TURN;
                actor->stateFlags |= ACTOR_STATE_BUSY;
                actor->stateFlags &= ~ACTOR_STATE_FREE;
            }
        } else
            action = GetWalkOrRun(actor);
    } else
        action = ACTION_IDLE;
    return action;
}
