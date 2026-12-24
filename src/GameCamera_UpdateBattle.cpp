#include "game/vec_copy.h"
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; { const Pos3W *q = &a; Vfpu_Vec3Scale(&r, q, k); } Copy(o, r); return o; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
struct Cam { char p00[0x70]; Pos3W viewEye, viewTarget; char p90[0x2A0]; Pos3W target, eye; char p350[0x8C]; int mode; char p3E0[4]; float aroundAngle; char p3E8[8]; int viewKind;
    void PutEye(Pos3W *r) const { r->x = eye.x; r->y = eye.y; r->z = eye.z; }
    int Mode() const { return mode; }
    void PutAt(Pos3W *r) const { r->x = target.x; r->y = target.y; r->z = target.z; } };
extern "C" {
void GameCamera_GetBattleView(Cam *, Pos3W *, Pos3W *, int);
void GameCamera_SetBattleMode(Cam *, int);
void GameCamera_UpdateBattle(Cam *cam)
{
    Pos3W t, eye, at, n;
    Pos3W *pt = &t, *pn = &n;
    Copy(t, cam->eye);
    eye = t;
    cam->PutAt(&t);
    at = t;
    int active = 1;
    switch (cam->mode) {
    case 0:
        cam->aroundAngle = 90.0f;
        GameCamera_GetBattleView(cam, &eye, &at, cam->viewKind);
        GameCamera_SetBattleMode(cam, 3);
        break;
    case 1:
        active = 0;
        break;
    case 2:
        GameCamera_GetBattleView(cam, &eye, &at, cam->viewKind);
        GameCamera_SetBattleMode(cam, 3);
        break;
    case 3:
        GameCamera_GetBattleView(cam, &eye, &at, cam->viewKind);
        Add(n, cam->viewEye, (eye - cam->viewEye) * 0.25f);
        eye = n;
        Add(n, cam->viewTarget, (at - cam->viewTarget) * 0.25f);
        at = n;
        break;
    case 4:
        GameCamera_GetBattleView(cam, &eye, &at, cam->viewKind);
        break;
    }
    if (active) {
        cam->eye = eye;
        cam->target = at;
    }
}
}
