struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
}
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct P3 { float x, y, z; };
struct __attribute__((aligned(16))) Mat { V4 a, b, c, d; };
typedef Mat Mi;
struct S { char pad0[0x14]; int f14; int f18; char pad1C[0x34]; int f50; char pad54[0x44]; int f98; };
struct Out { char pad0[0x108]; P3 f108; P3 f114; };
extern "C" {
extern int *g_Sound; int Sound_PlaySeIndex(int *, int, int, int, int, int); Mi func_08846EC0(S *, int, int); void Vfpu_Mat4Identity(Mat *); void Vfpu_Mat4Mul(Mi *, Mi *, Mat *);
void func_08954C50(Out *, Mi *); void func_08842908(S *, V *, int, V *); int Battle_Get(void);
}
inline void Sc(Mi &m, V4 &s) { Mat r; Vfpu_Mat4Identity(&r); r.a.x = s.x; r.b.y = s.y; r.c.z = s.z; Vfpu_Mat4Mul(&m, &m, &r); }
inline int Se(int id) { int a = 0; return Sound_PlaySeIndex(g_Sound, id, a, 0, 0x7F, 0x40); }
inline void Pos(Out *o, const P3 &p) { if (o) o->f108 = p; }
inline void Ang(Out *o, const P3 &p) { if (o) o->f114 = p; }
extern "C" int func_08848B48(S *s, Out *o, int st, int snd, int mask)
{
    int ret = -1;
    if (st == 0x21) return Se(snd);
    bool m = false, p = false;
    switch (st) {
    case 2: case 3: case 5: case 6: case 9: case 10: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: m = true; break;
    default: p = true; break;
    }
    if (m) {
        Mi t = func_08846EC0(s, st, 0);
        V4 pos = t.d; V4 sc; V4 *ps = &sc; sc.x = 100.0f; sc.y = 100.0f; sc.z = 100.0f; sc.w = 100.0f;
        Sc(t, sc);
        t.d = pos;
        Mi c = t;
        if (o) func_08954C50(o, &c);
    } else if (p) {
        V rot, pos; V *pp = &pos, *pr = &rot;
        func_08842908(s, pp, st, pr);
        if (s->f18 == 0x16 && s->f50 == 0x1F && s->f98 == 0) { V z; V *pz = &z; z.x = 0.0f; z.y = 0.0f; z.z = 0.0f; rot = z; }
        else if (s->f18 == 0x11 && s->f98 == 0) {
            if (s->f50 == 0x1F) { V z; V *pz = &z; z.x = 0.0f; z.y = 0.0f; z.z = 0.0f; rot = z; }
            else if (s->f50 == 0x18 || s->f50 == 0x19 || s->f50 == 0x1A) {
                if (!Battle_Get()) { V z; V *pz = &z; z.x = 0.0f; z.y = 0.0f; z.z = 0.0f; rot = z; }
                else if (s->f14 == 0 || s->f14 == 2) { V z; V *pz = &z; z.x = 0.0f; z.y = 1.5708f; z.z = 0.0f; rot = z; }
            }
        }
        P3 a = *(P3 *)pp; Pos(o, a);
        P3 b = *(P3 *)pr; Ang(o, b);
    }
    int v = mask; v &= snd; if (v != -1 && snd != -1) ret = Se(snd);
    return ret;
}
