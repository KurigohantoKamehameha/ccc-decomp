#include "game/vec.h"
#include "game/actor.h"
#include "game/game_camera.h"
#include "game/vec_copy.h"
extern "C" GameCamera *g_Camera;
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; const Pos3W *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(Pos3W &a, const Pos3W &b) { Pos3W n; Pos3W *p = &n; Add(n, a, b); a = n; }
struct Mat { Vec4A r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); void func_08998BD4(Vec4A *, Mat *, Vec4A *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }
inline float WL(float a) { if (a < -3.1415927f) a += 6.2831855f; return a; }
inline float Wrap(float a) { if (a > 3.1415927f) a -= 6.2831855f; else a = WL(a); return a; }

extern "C" {
extern int g_StickSteerFlags; extern float g_StickSteerYaw;
float Camera_GetYaw(void *); float Actor_GetStickTurn(Actor *, int *); float func_08988F74(float); float func_08988E4C(float); void Actor_SetRotationVec(Actor *, Pos3W *);
}
extern "C" void Actor_UpdateSteering(Actor *actor)
{
    int moved = 0;
    int flags = actor->stateFlags;
    GameCamera *cam = g_Camera;
    char *view = ((char *)&cam->camera);
    if (actor->stateFlags & 0x2000)
        return;
    float dt = actor->script.speed * 0.00390625f;
    if (!actor->kind) {
        int use = 1;
        if (cam->modeFrames < 2) {
            g_StickSteerFlags = 0;
            if (cam->prevMode != 1 && cam->prevMode != 6)
                g_StickSteerFlags |= 2;
            else {
                if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) || (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8))) {
                    int swap = 0;
                    if (cam->mode == 1 && cam->prevMode == 6)
                        swap = 1;
                    else if (cam->mode == 6 && cam->prevMode == 1)
                        swap = 1;
                    if (swap) {
                        g_StickSteerFlags |= 1;
                        use = 0;
                    } else
                        g_StickSteerFlags |= 2;
                } else
                    g_StickSteerFlags |= 2;
            }
        } else if (g_StickSteerFlags & 1) {
            if ((*(int *)&cam->flags) & 0x200)
                g_StickSteerFlags |= 2;
            else if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) || (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8)))
                use = 0;
            else {
                g_StickSteerFlags |= 2;
                g_StickSteerFlags &= ~1;
            }
        }
        if (use)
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
            float ang = Wrap(turn);
            ang += base;
            ang = Wrap(ang);
            Vec4A pos;
            Pos3W rot;
            Mat m;
            float x = actor->pos.x + actor->speed * actor->speedScale * func_08988F74(ang) * dt;
            float z = actor->pos.z + actor->speed * actor->speedScale * func_08988E4C(ang) * dt;
            pos.x = x;
            pos.z = z;
            pos.y = actor->pos.y;
            pos.w = 1.0f;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, ang);
            func_08998CAC(&m, &m, &pos);
            memcpy(((Mat *)&actor->right), &m, 0x40);
            rot.x = 0.0f;
            rot.y = ang;
            rot.z = 0.0f;
            Actor_SetRotationVec(actor, &rot);
        }
    }
    actor->speed += actor->acceleration * dt;
}
