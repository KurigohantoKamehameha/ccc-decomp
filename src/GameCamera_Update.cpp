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
struct Cam { char p00[0x48]; int f48; char p4C[4]; char f50[0x14]; float f64; char p68[8]; V f70, f80; char p90[0x10]; float fA0; char pA4[0x27C]; int kind; char p324[0xC]; V f330, f340; char p350[0x88]; int f3D8; char p3DC[0x104]; V f4E0, f4F0; char p500[0x58]; float f558; void *f55C; unsigned char f560, f561; char p562[0xE]; char f570[0x10]; float f580, f584;
    V At() const { return f330; } V Eye() const { return f340; } void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } void PutEye(V *r) const { r->x = f340.x; r->y = f340.y; r->z = f340.z; }
    void SetEye(V &t, const V *v) { if (v) t = *v; f340 = t; } void SetAt(V &t, const V *v) { if (v) t = *v; f330 = t; } };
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
    case 1: case 15: if (!g_GameState.f0) GameCamera_UpdateFollow(cam); break;
    case 2: GameCamera_UpdateBattle(cam); upd = 1; break;
    case 3: if (!g_GameState.f0) GameCamera_UpdateFixed(cam); break;
    case 4: if (g_GameState.f0) break; GameCamera_UpdateMove(cam); upd = 1;
    case 5: break;
    case 6: case 9: GameCamera_UpdateOnPath(cam); break;
    case 7: GameCamera_UpdateShot(cam); upd = 1; break;
    case 8: if (!g_GameState.f0) GameCamera_UpdateOrbit(cam); break;
    case 11: GameCamera_UpdateKeyMove(cam); break;
    case 12: {

        if (cam->f55C && !cam->f560) {
            cam->f558 += cam->f584;
            CamAnim_Apply(cam->f55C, cam->f50, &cam->f558, cam->f570, cam->f580, cam->f561);
        }
        g_Camera->SetEye(t, &cam->f70);
        g_Camera->SetAt(t, &cam->f80);
        GameCamera_SetFov(g_Camera, cam->f64);
        GameCamera_SetRoll(g_Camera, cam->fA0);
        break;
    }
    case 13: GameCamera_UpdateFollow(cam); break;
    case 14: GameCamera_UpdateBattleKey(cam); break;
    case 10: GameCamera_ApplyViewport(cam, 0); break;
    }
    if (upd) {
        Copy(u, cam->f340); cam->f4E0 = u;
        cam->PutAt(&u); cam->f4F0 = u;
    }
    GameCamera_UpdateShake(cam);
    GameCamera_StepRoll(cam);
    GameCamera_StepFov(cam);
    GameCamera_ApplyToCamera(cam);
    if (++cam->f3D8 >= 4) cam->f48 &= ~0x100;
}
}
