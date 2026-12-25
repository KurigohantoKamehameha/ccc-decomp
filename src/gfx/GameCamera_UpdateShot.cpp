#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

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

inline Pos3W NrmQ(const Pos3W &a)
{
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &a;
    Vfpu_Vec3Normalize(&r, q);
    Copy(o, r);
    return o;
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

inline float Sq(float v)
{
    return v * v;
}

inline float LenB(const Pos3W &d)
{
    return Vfpu_Sqrtf(Sq(d.x) + Sq(d.y) + Sq(d.z));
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
