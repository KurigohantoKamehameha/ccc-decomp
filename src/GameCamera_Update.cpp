#include "game/save.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
struct Cam { char p00[0x48]; int flags; char p4C[4]; char camera[0x14]; float fov; char p68[8]; V viewEye, viewTarget; char p90[0x10]; float roll; char pA4[0x27C]; int kind; char p324[0xC]; V target, eye; char p350[0x88]; int modeFrames; char p3DC[0x104]; V shakeEye, shakeTarget; char p500[0x58]; float camAnimTime; void *camAnim; unsigned char camAnimPaused, camAnimLoop; char p562[0xE]; char moveTarget[0x10]; float moveYaw, moveScale;
    V At() const { return target; } V Eye() const { return eye; } void PutAt(V *r) const { r->x = target.x; r->y = target.y; r->z = target.z; } void PutEye(V *r) const { r->x = eye.x; r->y = eye.y; r->z = eye.z; }
    void SetEye(V &t, const V *v) { if (v) t = *v; eye = t; } void SetAt(V &t, const V *v) { if (v) t = *v; target = t; } };
extern "C" {
extern Cam *g_Camera;
void GameCamera_UpdateFollow(Cam *); void GameCamera_UpdateBattle(Cam *); void GameCamera_UpdateFixed(Cam *); void GameCamera_UpdateMove(Cam *); void GameCamera_UpdateOnPath(Cam *); void GameCamera_UpdateShot(Cam *);
void GameCamera_UpdateOrbit(Cam *); void GameCamera_UpdateKeyMove(Cam *); void GameCamera_UpdateBattleKey(Cam *); void GameCamera_ApplyViewport(Cam *, int); void GameCamera_UpdateShake(Cam *); void GameCamera_StepRoll(Cam *); void GameCamera_StepFov(Cam *); void GameCamera_ApplyToCamera(Cam *);
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);
void GameCamera_SetFov(Cam *, float); void GameCamera_SetRoll(Cam *, float);
void GameCamera_Update(Cam *cam)
{
    int upd = 0;
    V t, u;V *pt = &t, *pu = &u;
    switch (cam->kind) {
    case 1: case 15: if (!g_GameState.pauseMode) GameCamera_UpdateFollow(cam); break;
    case 2: GameCamera_UpdateBattle(cam); upd = 1; break;
    case 3: if (!g_GameState.pauseMode) GameCamera_UpdateFixed(cam); break;
    case 4: if (g_GameState.pauseMode) break; GameCamera_UpdateMove(cam); upd = 1;
    case 5: break;
    case 6: case 9: GameCamera_UpdateOnPath(cam); break;
    case 7: GameCamera_UpdateShot(cam); upd = 1; break;
    case 8: if (!g_GameState.pauseMode) GameCamera_UpdateOrbit(cam); break;
    case 11: GameCamera_UpdateKeyMove(cam); break;
    case 12: {

        if (cam->camAnim && !cam->camAnimPaused) {
            cam->camAnimTime += cam->moveScale;
            CamAnim_Apply(cam->camAnim, cam->camera, &cam->camAnimTime, cam->moveTarget, cam->moveYaw, cam->camAnimLoop);
        }
        g_Camera->SetEye(t, &cam->viewEye);
        g_Camera->SetAt(t, &cam->viewTarget);
        GameCamera_SetFov(g_Camera, cam->fov);
        GameCamera_SetRoll(g_Camera, cam->roll);
        break;
    }
    case 13: GameCamera_UpdateFollow(cam); break;
    case 14: GameCamera_UpdateBattleKey(cam); break;
    case 10: GameCamera_ApplyViewport(cam, 0); break;
    }
    if (upd) {
        Copy(u, cam->eye); cam->shakeEye = u;
        cam->PutAt(&u); cam->shakeTarget = u;
    }
    GameCamera_UpdateShake(cam);
    GameCamera_StepRoll(cam);
    GameCamera_StepFov(cam);
    GameCamera_ApplyToCamera(cam);
    if (++cam->modeFrames >= 4) cam->flags &= ~0x100;
}
}
