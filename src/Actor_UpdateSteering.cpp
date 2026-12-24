#include "game/actor.h"
#include "game/game_camera.h"
#include "game/mat4_axes.h"
#include "game/vec_ops.h"

extern "C" GameCamera *g_Camera;
extern "C" {
void Vfpu_Mat4Identity(Mat4Axes *);
void sceVfpuMatrix4RotX(Mat4Axes *, Mat4Axes *, float);
void sceVfpuMatrix4RotY(Mat4Axes *, Mat4Axes *, float);
void func_08998CAC(Mat4Axes *, Mat4Axes *, Vec4A *);
void func_08998BD4(Vec4A *, Mat4Axes *, Vec4A *);
void *memcpy(void *, const void *, unsigned);
double fabs(double);
float sceVfpuScalarAtan2(float, float);
}

inline float WrapLow(float angle)
{
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

inline float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else
        angle = WrapLow(angle);
    return angle;
}

extern "C" {
extern int g_StickSteerFlags;
extern float g_StickSteerYaw;
float Camera_GetYaw(Camera *);
float Actor_GetStickTurn(Actor *, int *);
float func_08988F74(float);
float func_08988E4C(float);
void Actor_SetRotationVec(Actor *, Pos3W *);
}

extern "C" void Actor_UpdateSteering(Actor *actor)
{
    int moved = 0;
    int flags = actor->stateFlags;
    GameCamera *camera = g_Camera;
    Camera *view = &camera->camera;
    if (actor->stateFlags & ACTOR_STATE_NO_STEERING)
        return;
    float dt = actor->script.speed * 0.00390625f;
    if (!actor->kind) {
        int useCamera = 1;
        if (camera->modeFrames < 2) {
            g_StickSteerFlags = 0;
            if (camera->prevMode != 1 && camera->prevMode != 6)
                g_StickSteerFlags |= 2;
            else {
                if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) || (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8))) {
                    int swap = 0;
                    if (camera->mode == 1 && camera->prevMode == 6)
                        swap = 1;
                    else if (camera->mode == 6 && camera->prevMode == 1)
                        swap = 1;
                    if (swap) {
                        g_StickSteerFlags |= 1;
                        useCamera = 0;
                    } else
                        g_StickSteerFlags |= 2;
                } else
                    g_StickSteerFlags |= 2;
            }
        } else if (g_StickSteerFlags & 1) {
            if (camera->flags & 0x200)
                g_StickSteerFlags |= 2;
            else if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) || (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8)))
                useCamera = 0;
            else {
                g_StickSteerFlags |= 2;
                g_StickSteerFlags &= ~1;
            }
        }
        if (useCamera)
            g_StickSteerYaw = Camera_GetYaw(view);
    }
    if (actor->speed != 0.0f) {
        float turn = Actor_GetStickTurn(actor, &moved);
        if (moved) {
            float base = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
            if (turn * 57.29578f > actor->maxTurn)
                turn = actor->maxTurn * 0.017453292f;
            else if (turn * 57.29578f < -actor->maxTurn)
                turn = actor->maxTurn * -0.017453292f;
            float angle = WrapAngle(turn);
            angle += base;
            angle = WrapAngle(angle);
            Vec4A position;
            Pos3W rotation;
            Mat4Axes matrix;
            float x = actor->pos.x + actor->speed * actor->speedScale * func_08988F74(angle) * dt;
            float z = actor->pos.z + actor->speed * actor->speedScale * func_08988E4C(angle) * dt;
            position.x = x;
            position.z = z;
            position.y = actor->pos.y;
            position.w = 1.0f;
            Vfpu_Mat4Identity(&matrix);
            sceVfpuMatrix4RotY(&matrix, &matrix, angle);
            func_08998CAC(&matrix, &matrix, &position);
            memcpy(&actor->right, &matrix, 0x40);
            rotation.x = 0.0f;
            rotation.y = angle;
            rotation.z = 0.0f;
            Actor_SetRotationVec(actor, &rotation);
        }
    }
    actor->speed += actor->acceleration * dt;
}
