struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct A { char p[0x1C]; int f1C; char q[0x934 - 0x20]; A *f934; char r[0xA20 - 0x938]; V pos; };
extern "C" { void Vfpu_Vec3Sub(V *, const V *, const V *); float sceVfpuScalarAtan2(float, float); void Actor_SetPosVec(A *, const V *); void Actor_SetRotY(A *, float); }
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Len2(const V &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
extern "C" void Actor_SwapWithPartner(const V *p, const V *q, A *o)
{
    if ((o->f1C & 0x4000) && o->f934) {
        V a, b, t; V *pt = &t;
        Sub(a, *p, o->pos);
        Sub(b, *p, o->f934->pos);
        if (Len2(a) < Len2(b)) {
            V d = o->f934->pos;
            Actor_SetPosVec(o->f934, &o->pos);
            Actor_SetPosVec(o, &d);
            Sub(t, *q, o->pos);
            d = t;
            Actor_SetRotY(o, sceVfpuScalarAtan2(d.x, d.z));
            Sub(t, *q, o->f934->pos);
            d = t;
            Actor_SetRotY(o->f934, sceVfpuScalarAtan2(d.x, d.z));
        }
    }
}
