struct __attribute__((aligned(16))) V { float x, y, z; int w;  };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
extern "C" {
void Vfpu_Vec3Sub(V3 *, const V *, const V *);
void Vfpu_Vec3Add(V3 *, const V *, const V *);
void Vfpu_Vec3Scale(V3 *, const V *, float);
void Vfpu_Vec3Normalize(V3 *, const V *);
float Vfpu_Sqrtf(float);
}
inline void Copy(V &o, const V3 &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V3 r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V3 r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Point { float x, y, z; };
struct Actor;
struct Cam { char p00[0x320]; int mode; char p324[0xC]; V f330, f340; char p350[0x10]; V f360, f370; char p380[0x3C]; int kind; V f3C0; int path; };
extern "C" {
Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, V *); const Point *func_089683F0(int, int *);
int func_08919BB0(V *, V *, V *, V *); void func_0882E914(Cam *, V *);
}
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
extern "C" void func_0882E420(Cam *o)
{
    V p, d, seg[2], c, eye, at, pos;
    int count;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    V *pp = &pos;
    Actor *a = Actor_FindByKind(o->kind);
    if (!a)
        return;
    Actor_GetPos(a, &p);
    const Point *q = func_089683F0(o->path, &count);
    if (!q)
        return;
    float best = 999999.9f;
    int n = 0;
    V n1, dv, n2, n3;
    V *p1 = &n1, *pn = &n2, *pm = &n3;
    for (int i = 0; i < count; i++, q++) {
        seg[n].x = q->x;
        seg[n].y = q->y;
        seg[n].z = q->z;
        n++;
        if (n == 2) {
            if (func_08919BB0(&c, &seg[0], &seg[1], &p)) {
                Sub(n1, c, p);
                dv = n1;
                float len = Len(dv);
                if (len < best) {
                    best = len;
                    pos = c;
                }
            }
            seg[0] = seg[1];
            n = 1;
        }
    }
    if (o->mode == 9) {
        Add(n2, pos, o->f3C0);
        eye = n2;
        Add(n2, p, o->f360);
        at = n2;
        func_0882E914(o, &at);
    } else {
        V dir;
        Sub(n3, o->f360, o->f370);
        d = n3;
        float len = Len(d);
        Nrm(dir, d);
        Mul(n3, dir, -len);
        d = n3;
        pos += o->f3C0;
        Add(n3, pos, d);
        eye = n3;
        at = pos;
    }
    o->f340 = eye;
    o->f330 = at;
}
