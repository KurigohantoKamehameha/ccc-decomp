#include "game/actor.h"
#include "game/game_camera.h"
#include "game/mat4_axes.h"
#include "game/vec_ops.h"

extern "C" GameCamera *g_Camera;
extern "C" {
void Vfpu_Mat4Identity(Mat4Axes *);
void sceVfpuMatrix4RotY(Mat4Axes *, Mat4Axes *, float);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat4Axes *, Vec4A *);
float sceVfpuScalarAtan2(float, float);
float Vfpu_Vec3Dot(const Pos3W *, const Pos3W *);
void Vfpu_Vec3Cross(Pos3W *, const Pos3W *, const Pos3W *);
float acosf(float);
float Camera_GetYaw(Camera *);
extern int g_StickSteerFlags;
extern float g_StickSteerYaw;
}

inline void Transform(Pos3W &v, Mat4Axes &matrix)
{
    Vec4A r, q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, &matrix, &q);
    if (r.w != 0.0f) {
        v.x = r.x / r.w;
        v.y = r.y / r.w;
        v.z = r.z / r.w;
    } else {
        v.x = r.x;
        v.y = r.y;
        v.z = r.z;
    }
}

extern "C" float Actor_GetStickTurn(Actor *actor, int *out)
{
    Pos3W unit;
    Mat4Axes matrix;
    Pos3W forward, input, normal;
    Camera *view = &g_Camera->camera;
    int moved = 0;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    float base = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, base);
    Transform(forward, matrix);
    Normalize(unit, forward);
    forward = unit;
    input.x = 0.0f;
    input.y = 0.0f;
    input.z = 0.0f;
    if (actor->stickX != 0.0f || actor->stickY != 0.0f) {
        input.x = actor->stickX;
        input.z = -actor->stickY;
        moved = 1;
    } else {
        if (actor->buttons[0] & 2) {
            input.x = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 1) {
            input.x = 1.0f;
            moved = 1;
        }
        if (actor->buttons[0] & 4) {
            input.z = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 8) {
            input.z = 1.0f;
            moved = 1;
        }
    }
    if (!(actor->options & 4) && (actor->speed != 0.0f || actor->acceleration != 0.0f)) {
        if (out) {
            *out = 1;
            return 0.0f;
        }
    } else if (out)
        *out = moved;
    if (moved) {
        Normalize(normal, input);
        Pos3W *cross = &normal;
        input = normal;
        float yaw;
        if (actor->kind != 0 || !(g_StickSteerFlags & 1))
            yaw = Camera_GetYaw(view);
        else
            yaw = g_StickSteerYaw;
        if (!(actor->kind | (g_StickSteerFlags & 1))) {
            if (g_Camera->mode != 1 && g_Camera->smoothFrame < 0x1E)
                yaw = g_Camera->smoothYawGoal;
        }
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotY(&matrix, &matrix, -yaw);
        Transform(input, matrix);
        Normalize(normal, input);
        input = normal;
        yaw = Vfpu_Vec3Dot(&forward, &input);
        if (yaw >= 0.99995f)
            yaw = 1.0f;
        else if (yaw <= -0.99995f)
            yaw = -1.0f;
        yaw = acosf(yaw);
        Vfpu_Vec3Cross(cross, &forward, &input);
        forward = normal;
        if (forward.y < 0.0f)
            yaw = -yaw;
        return yaw;
    }
    return 0.0f;
}
