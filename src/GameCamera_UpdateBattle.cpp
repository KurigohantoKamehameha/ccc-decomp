struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; { const V *q = &a; Vfpu_Vec3Scale(&r, q, k); } Copy(o, r); return o; }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
struct Cam { char p00[0x70]; V viewEye, viewTarget; char p90[0x2A0]; V target, eye; char p350[0x8C]; int mode; char p3E0[4]; float aroundAngle; char p3E8[8]; int viewKind;
    void PutEye(V *r) const { r->x = eye.x; r->y = eye.y; r->z = eye.z; }
    int Mode() const { return mode; }
    void PutAt(V *r) const { r->x = target.x; r->y = target.y; r->z = target.z; } };
extern "C" {
void GameCamera_GetBattleView(Cam *, V *, V *, int);
void GameCamera_SetBattleMode(Cam *, int);
void GameCamera_UpdateBattle(Cam *cam)
{
    V t, eye, at, n;
    V *pt = &t, *pn = &n;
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
