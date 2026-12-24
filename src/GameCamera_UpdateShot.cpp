#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

inline void Add3(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline Pos3W Nrm(const Pos3W &a)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
    return o;
}

inline float Len2(const Pos3W &d)
{
    float x = d.x, y = d.y, z = d.z;
    return Vfpu_Sqrtf(x * x + y * y + z * z);
}

inline float Len3(const Pos3W &d)
{
    float r = d.x * d.x + d.y * d.y;
    r += d.z * d.z;
    return Vfpu_Sqrtf(r);
}

inline float Dot(const Pos3W &a, const Pos3W &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float Len4(const Pos3W &d)
{
    return Vfpu_Sqrtf(Dot(d, d));
}

inline Pos3W NrmQ(const Pos3W &a)
{
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &a;
    Vfpu_Vec3Normalize(&r, q);
    Copy(o, r);
    return o;
}

inline Pos3W NrmR(const Pos3W &a)
{
    Pos3W o;
    Pos3W r;
    Pos3W *q = &r;
    Vfpu_Vec3Normalize(q, &a);
    Copy(o, r);
    return o;
}

inline void AddQ(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    const Pos3W *q = &b;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
}

inline void AddR(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Pos3W *q = &r;
    Vfpu_Vec3Add(q, &a, &b);
    Copy(o, r);
}

inline Pos3W PlusQ(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &b;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
    return o;
}

inline Pos3W PlusR(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    Pos3W *q = &r;
    Vfpu_Vec3Add(q, &a, &b);
    Copy(o, r);
    return o;
}

inline Pos3W PlusS(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    const Pos3W *p = &a;
    Vfpu_Vec3Add(&r, p, &b);
    Copy(o, r);
    return o;
}

inline float LenZ(const Pos3W &d)
{
    float z = d.z;
    return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + z * z);
}

inline float LenP(const Pos3W &d)
{
    const Pos3W *p = &d;
    return Vfpu_Sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
}

inline float LenQ(const Pos3W &d)
{
    float x = d.x * d.x, y = d.y * d.y, z = d.z * d.z;
    return Vfpu_Sqrtf(x + y + z);
}

inline Pos3W Dir(const Pos3W &a, const Pos3W &b)
{
    Pos3W d = a - b;
    return Nrm(d);
}

struct GameCamera {
    char p00[0x70];
    Pos3W viewEye, viewTarget;
    char p90[0x2A0];
    Pos3W target, eye;
    char p350[0xA4];
    int shotId;
    char p3F8[0x18];
    int shotFrame;
    char p414[0xC];
    Pos3W shotEye, shotTarget;
    char p440[8];
    int blendShots[8];
    float blendRates[8];

    void PutAt(Pos3W *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }
};

extern "C" {
int GameCamera_PlaceForShot(GameCamera *, Pos3W *, Pos3W *, BattleCameraShot *);
}

inline void EaseA(float &r, const int &mode, int d, int tot, const float &a, const float &b)
{
    if (d >= tot)
        r = a + b;
    else
        switch (mode) {
        case 0:
            if (d > 0) {
                r = a + (a + b - a) * (float)d / (float)tot;
                break;
            }
            r = a;
            break;
        case 1:
            if (d > 0) {
                r = a + (a + b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2);
                break;
            }
            r = a;
            break;
        case 2:
            if (d > 0) {
                r = a + (a + b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2);
                break;
            }
            r = a;
            break;
        }
}

inline void EaseB(float &r, const int &mode, int d, int tot, float a, const float &b)
{
    if (d >= tot)
        r = b;
    else
        switch (mode) {
        case 0:
            r = a + (b - a) * (float)d / (float)tot;
            break;
        case 1:
            r = a + (b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2);
            break;
        case 2:
            r = a + (b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2);
            break;
        }
}

inline void Mix(GameCamera *s, Pos3W &p, Pos3W &q, Pos3W &n, float k, int m)
{
    if (m) {
        p = s->viewEye + (p - s->viewEye) * k;
        q = s->viewTarget + (q - s->viewTarget) * k;
    } else {
        Add3(n, s->viewEye, (p - s->viewEye) * k);
        p = n;
        Add3(n, s->viewTarget, (q - s->viewTarget) * k);
        q = n;
    }
}

inline void AddS(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    const Pos3W *p = &a;
    Vfpu_Vec3Add(&r, p, &b);
    Copy(o, r);
}

inline void AddT(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    const Pos3W *p = &a, *q = &b;
    Vfpu_Vec3Add(&r, p, q);
    Copy(o, r);
}

inline void AddU(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    const Pos3W *q = &b, *p = &a;
    Pos3W *z = &r;
    Vfpu_Vec3Add(z, p, q);
    Copy(o, r);
}

inline float LenA(const Pos3W &d)
{
    float x = d.x, y = d.y;
    x *= x;
    y *= y;
    float z = d.z;
    z *= z;
    return Vfpu_Sqrtf(x + y + z);
}

inline float Sq(float v)
{
    return v * v;
}

inline float LenB(const Pos3W &d)
{
    return Vfpu_Sqrtf(Sq(d.x) + Sq(d.y) + Sq(d.z));
}

inline float LenC(Pos3W d)
{
    return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

inline float LenD(const Pos3W &a, const Pos3W &b)
{
    return Length(a - b);
}

inline void Sub3(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Mul3(Pos3W &o, const Pos3W &a, float k)
{
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline float Rad(float w)
{
    return w * 0.017453292f;
}

inline void Rot2(Pos3W *r, const Pos3W *a, const Pos3W *u, float w)
{
    Vec3_RotateAxis((Vec3W *)r, (Vec3W *)a, (Vec3W *)u, w * 0.017453292f);
}

inline void Rot3(Pos3W &r, const Pos3W &a, const Pos3W &u, float w)
{
    Pos3W *pr = &r;
    const Pos3W *pa = &a, *pu = &u;
    w = w * 0.017453292f;
    Vec3_RotateAxis((Vec3W *)pr, (Vec3W *)pa, (Vec3W *)pu, w);
}

inline void Rot4(Pos3W &r, const Pos3W &a, const Pos3W &u, const float &w)
{
    Vec3_RotateAxis((Vec3W *)&r, (Vec3W *)&a, (Vec3W *)&u, w * 0.017453292f);
}

inline Pos3W Rot5(const Pos3W &a, const Pos3W &u, float w)
{
    Pos3W r;
    Vec3_RotateAxis((Vec3W *)&r, (Vec3W *)&a, (Vec3W *)&u, w * 0.017453292f);
    return r;
}

inline void Rot6(Pos3W *r, const Pos3W &a, const Pos3W &u, float w)
{
    Vec3_RotateAxis((Vec3W *)r, (Vec3W *)&a, (Vec3W *)&u, w * 0.017453292f);
}

inline void Rot(Pos3W &r, const Pos3W &a, const Pos3W &u, float w)
{
    Vec3_RotateAxis((Vec3W *)&r, (Vec3W *)&a, (Vec3W *)&u, w * 0.017453292f);
}

extern "C" void GameCamera_UpdateShot(GameCamera *cam)
{
    Battle *b = Battle_Get();
    if (!b)
        return;
    Pos3W t;
    Pos3W *pt = &t;
    BattleCameraData *c = b->camera;
    int id = cam->shotId;
    BattleCameraShot e = c->shots[id];
    Pos3W p, q, n;
    Pos3W *pn = &n;
    Copy(t, cam->eye);
    p = t;
    cam->PutAt(&t);
    q = t;
    int wp = 1, wq = 1;
    if (e.kind == 0 && cam->shotFrame > 0) {
        wq = 0;
        wp = 0;
    } else {
        float k = 0.25f;
        for (unsigned int i = 0; i < 8; i++)
            if (id == cam->blendShots[i]) {
                k = cam->blendRates[i];
                break;
            }
        int go = 1;
        if (e.kind == 2 && cam->shotFrame > 0)
            wp = 0;
        else if (e.kind == 3 && cam->shotFrame > 0) {
            go = 0;
            wp = 0;
            wq = 0;
        } else if (e.kind == 4 && e.frames < cam->shotFrame) {
            go = 0;
            wp = 0;
            wq = 0;
        }
        if (go && GameCamera_PlaceForShot(cam, &p, &q, &e)) {
            cam->shotEye = p;
            cam->shotTarget = q;
            if (e.kind != 0 && e.kind != 2 && e.kind != 4) {
                if (go) {
                    Add3(n, cam->viewEye, (p - cam->viewEye) * k);
                    p = n;
                    Add3(n, cam->viewTarget, (q - cam->viewTarget) * k);
                    q = n;
                } else {
                    p = cam->viewEye + (p - cam->viewEye) * k;
                    q = cam->viewTarget + (q - cam->viewTarget) * k;
                }
            }
        }
    }
    if (e.dollyStart > 0) {
        int d = cam->shotFrame - e.dollyStart;
        if (d >= 0) {
            float v = 0.0f;
            EaseA(v, e.mode, d, e.dollyFrames, e.dist, e.endDist);
            {
                const Pos3W &d = p - q;
                p = PlusQ(q, Nrm(d) * v);
            }
            {
                Pos3W x;
                Pos3W *px = &x;
            }
            wp = 1;
        }
    }
    if (e.orbitStart > 0) {
        int d = cam->shotFrame - e.orbitStart;
        if (d >= 0) {
            float a = 0.0f;
            float w = a;
            EaseB(w, e.mode, d, e.orbitFrames, a, e.orbitAngle);
            {
                Pos3W df, m, up;
                Pos3W *pf = &df;
                Pos3W *pm = &m;
                const Pos3W *pu = &up;
                up.x = a;
                up.y = 1.0f;
                up.z = a;
                Pos3W dir = NrmQ(p - q);
                Pos3W r;
                const Pos3W *pd = &dir;
                Sub3(df, p, q);
                float len = LenB(df);
                Vec3_RotateAxis((Vec3W *)&r, (Vec3W *)pd, (Vec3W *)pu, w * 0.017453292f);
                Mul3(df, r, len);
                Add3(m, q, df);
                p = m;
            }
        }
    }
    if (wp)
        cam->eye = p;
    if (wq)
        cam->target = q;
    cam->shotFrame++;
}
