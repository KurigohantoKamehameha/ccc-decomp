#include "game/vec.h"

struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Tween { int mode, time, dur, fC; Vec3WA from, to, delta, cur; };
struct Track { int f0, f4, f8, fC; Tween tw[3]; };
struct Slot { int f0, f4, f8; Track *track; };
struct Bone { char pad0[0x24]; int mtx; char pad28[0x10]; };
struct Model { char pad0[0x18]; int numBones; Bone *bones; };
struct Obj { int flags; Model *mdl; char pad8[0x128]; Mat44A *base; Mat44A *local; char pad138[0xCC]; Slot *slots; };
extern "C" {
void Vfpu_Vec3Sub(Vec *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec *, const Vec3WA *, float);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void sceVfpuMatrix4Rot(Mat44A *, const Mat44A *, const Vec4A *);
void func_08998CAC(Mat44A *, const Mat44A *, const Vec4A *);
void Model_UpdateBoneTweens(Obj *);
}
inline void Copy(Vec3WA &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vec *pr = &r; Vfpu_Vec3Add(pr, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void AddTo(Vec3WA *o, const Vec3WA &d) { Vec3WA t; Vec3WA *pt = &t; Add(t, *o, d); *o = t; }
inline void Scale(Mat44A *d, const Vec4A &s) { Mat44A m; Vfpu_Mat4Identity(&m); m.m[0][0] = s.x; m.m[1][1] = s.y; m.m[2][2] = s.z; Vfpu_Mat4Mul(d, d, &m); }
void Model_UpdateBoneTweens(Obj *o) {
    Tween *tw = 0;
    if (!(o->flags & 0x200)) return;
    for (int i = 0; i < o->mdl->numBones; i++) {
        Bone *bone = &o->mdl->bones[i];
        Track *track = o->slots[i].track;
        if (!track) continue;
        int active = 0;
        for (int j = 0; j < 3; j++) {
            switch (j) {
            case 0: tw = &o->slots[i].track->tw[0]; break;
            case 1: tw = &o->slots[i].track->tw[1]; break;
            case 2: tw = &o->slots[i].track->tw[2]; break;
            }
            if (tw->mode) switch (tw->mode) {
            case 1: {
                tw->time++;
                if (tw->time >= tw->dur) tw->cur = tw->to;
                else {
                    Vec3WA r, a, b, c; Vec3WA *pr = &r;
                    Sub(c, tw->to, tw->from); Mul(b, c, 1.0f / (float)tw->dur); Mul(a, b, (float)tw->time); Add(r, tw->from, a);
                    tw->cur = r;
                }
                active = 1;
                break;
            }
            case 2: {
                int t = ++tw->time, d = tw->dur;
                if (t >= d) tw->cur = tw->to;
                else {
                    Vec3WA r, a, b, c; Vec3WA *pr = &r;
                    t *= t; d *= d;
                    while (t > 0x40000) { t /= 2; d /= 2; }
                    Sub(c, tw->to, tw->from); Mul(b, c, (float)t); Mul(a, b, 1.0f / (float)d); Add(r, tw->from, a);
                    tw->cur = r;
                }
                active = 1;
                break;
            }
            case 3: {
                int t = ++tw->time, d = tw->dur;
                if (t >= d) tw->cur = tw->to;
                else {
                    Vec3WA r, a, b, c; Vec3WA *pr = &r;
                    t = d - t; t *= t; d *= d;
                    while (t > 0x40000) { t /= 2; d /= 2; }
                    Sub(c, tw->from, tw->to); Mul(b, c, (float)t); Mul(a, b, 1.0f / (float)d); Add(r, tw->to, a);
                    tw->cur = r;
                }
                active = 1;
                break;
            }
            case 4:
                AddTo(&tw->cur, tw->delta);
                if (tw->cur.x <= tw->from.x) tw->cur.x += tw->to.x - tw->from.x;
                if (tw->cur.x > tw->to.x) tw->cur.x += tw->from.x - tw->to.x;
                if (tw->cur.y <= tw->from.y) tw->cur.y += tw->to.y - tw->from.y;
                if (tw->cur.y > tw->to.y) tw->cur.y += tw->from.y - tw->to.y;
                if (tw->cur.z <= tw->from.z) tw->cur.z += tw->to.z - tw->from.z;
                if (tw->cur.z > tw->to.z) tw->cur.z += tw->from.z - tw->to.z;
                active = 1;
                break;
            case 5:
                AddTo(&tw->cur, tw->delta);
                active = 1;
                break;
            case 6: {
                tw->time++;
                if (tw->time < tw->dur) {
                    Vec3WA r, a, b, c; Vec3WA *pr = &r;
                    Sub(c, tw->to, tw->from); Mul(b, c, 1.0f / (float)tw->dur); Mul(a, b, (float)tw->time); Add(r, tw->from, a);
                    tw->cur = r;
                } else {
                    tw->time = 0;
                    tw->cur = tw->to;
                    tw->mode = 7;
                }
                active = 1;
                break;
            }
            case 7: {
                tw->time++;
                if (tw->time < tw->dur) {
                    Vec3WA r, a, b, c; Vec3WA *pr = &r;
                    Sub(c, tw->from, tw->to); Mul(b, c, 1.0f / (float)tw->dur); Mul(a, b, (float)tw->time); Add(r, tw->to, a);
                    tw->cur = r;
                } else {
                    tw->time = 0;
                    tw->cur = tw->from;
                    tw->mode = 6;
                }
                active = 1;
                break;
            }
            }
        }
        if (active) {
            Vec4A v;
            Vfpu_Mat4Identity(&o->local[bone->mtx]);
            v.x = track->tw[1].cur.x; v.y = track->tw[1].cur.y; v.z = track->tw[1].cur.z; v.w = 1.0f;
            Scale(&o->local[bone->mtx], v);
            v.x = track->tw[2].cur.x * 0.017453292f; v.y = track->tw[2].cur.y * 0.017453292f; v.z = track->tw[2].cur.z * 0.017453292f; v.w = 1.0f;
            sceVfpuMatrix4Rot(&o->local[bone->mtx], &o->local[bone->mtx], &v);
            v.x = track->tw[0].cur.x; v.y = track->tw[0].cur.y; v.z = track->tw[0].cur.z; v.w = 1.0f;
            func_08998CAC(&o->local[bone->mtx], &o->local[bone->mtx], &v);
            Vfpu_Mat4Mul(&o->local[bone->mtx], &o->local[bone->mtx], &o->base[bone->mtx]);
        }
    }
}
