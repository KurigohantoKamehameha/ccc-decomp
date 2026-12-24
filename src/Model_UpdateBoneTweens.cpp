#include "game/model.h"
#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/model_data.h"
#include "game/model_parts.h"

struct Track {
    int f0, f4, f8, fC;
    BoneTween tw[3];
};

struct Bone {
    char pad0[0x24];
    int mtx;
    char pad28[0x10];
};

extern "C" {
void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3Copy *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3Copy *, const Vec3WA *, float);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void sceVfpuMatrix4Rot(Mat44A *, const Mat44A *, const Vec4A *);
void Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const Vec4A *);
void Model_UpdateBoneTweens(Model *);
}

inline void Copy(Vec3WA &o, const Vec3Copy &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vec3Copy *pr = &r;
    Vfpu_Vec3Add(pr, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void AddTo(Vec3WA *o, const Vec3WA &d)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    Add(t, *o, d);
    *o = t;
}

inline void Scale(Mat44A *d, const Vec4A &s)
{
    Mat44A m;
    Vfpu_Mat4Identity(&m);
    m.m[0][0] = s.x;
    m.m[1][1] = s.y;
    m.m[2][2] = s.z;
    Vfpu_Mat4Mul(d, d, &m);
}

void Model_UpdateBoneTweens(Model *o)
{
    BoneTween *tw = 0;
    if (!(((int)o->flags) & 0x200))
        return;
    for (int i = 0; i < ((ModelData *)o->data)->meshCount; i++) {
        Bone *bone = &((Bone *)((ModelData *)o->data)->meshes)[i];
        Track *track = ((Track *)((ModelPartCmds *)o->parts)[i].tweens);
        if (!track)
            continue;
        int active = 0;
        for (int j = 0; j < 3; j++) {
            switch (j) {
            case 0:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[0];
                break;
            case 1:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[1];
                break;
            case 2:
                tw = &((Track *)((ModelPartCmds *)o->parts)[i].tweens)->tw[2];
                break;
            }
            if (tw->mode)
                switch (tw->mode) {
                case 1: {
                    tw->time++;
                    if (tw->time >= tw->duration)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 2: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 3: {
                    int t = ++tw->time, d = tw->duration;
                    if (t >= d)
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                    else {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        t = d - t;
                        t *= t;
                        d *= d;
                        while (t > 0x40000) {
                            t /= 2;
                            d /= 2;
                        }
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, (float)t);
                        Mul(a, b, 1.0f / (float)d);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    }
                    active = 1;
                    break;
                }
                case 4:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    if (tw->current.x <= tw->from.x)
                        tw->current.x += tw->to.x - tw->from.x;
                    if (tw->current.x > tw->to.x)
                        tw->current.x += tw->from.x - tw->to.x;
                    if (tw->current.y <= tw->from.y)
                        tw->current.y += tw->to.y - tw->from.y;
                    if (tw->current.y > tw->to.y)
                        tw->current.y += tw->from.y - tw->to.y;
                    if (tw->current.z <= tw->from.z)
                        tw->current.z += tw->to.z - tw->from.z;
                    if (tw->current.z > tw->to.z)
                        tw->current.z += tw->from.z - tw->to.z;
                    active = 1;
                    break;
                case 5:
                    AddTo(((Vec3WA *)&tw->current), (*(Vec3WA *)&tw->step));
                    active = 1;
                    break;
                case 6: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->to), (*(Vec3WA *)&tw->from));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->from), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->to);
                        tw->mode = 7;
                    }
                    active = 1;
                    break;
                }
                case 7: {
                    tw->time++;
                    if (tw->time < tw->duration) {
                        Vec3WA r, a, b, c;
                        Vec3WA *pr = &r;
                        Sub(c, (*(Vec3WA *)&tw->from), (*(Vec3WA *)&tw->to));
                        Mul(b, c, 1.0f / (float)tw->duration);
                        Mul(a, b, (float)tw->time);
                        Add(r, (*(Vec3WA *)&tw->to), a);
                        (*(Vec3WA *)&tw->current) = r;
                    } else {
                        tw->time = 0;
                        (*(Vec3WA *)&tw->current) = (*(Vec3WA *)&tw->from);
                        tw->mode = 6;
                    }
                    active = 1;
                    break;
                }
                }
        }
        if (active) {
            Vec4A v;
            Vfpu_Mat4Identity(&(*(Mat44A **)&o->boneMatrices)[bone->mtx]);
            v.x = track->tw[1].current.x;
            v.y = track->tw[1].current.y;
            v.z = track->tw[1].current.z;
            v.w = 1.0f;
            Scale(&(*(Mat44A **)&o->boneMatrices)[bone->mtx], v);
            v.x = track->tw[2].current.x * 0.017453292f;
            v.y = track->tw[2].current.y * 0.017453292f;
            v.z = track->tw[2].current.z * 0.017453292f;
            v.w = 1.0f;
            sceVfpuMatrix4Rot(
                &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &v);
            v.x = track->tw[0].current.x;
            v.y = track->tw[0].current.y;
            v.z = track->tw[0].current.z;
            v.w = 1.0f;
            Vfpu_Mat4Translate(
                &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx], &v);
            Vfpu_Mat4Mul(&(*(Mat44A **)&o->boneMatrices)[bone->mtx], &(*(Mat44A **)&o->boneMatrices)[bone->mtx],
                &(*(Mat44A **)&o->skinMatrices)[bone->mtx]);
        }
    }
}
