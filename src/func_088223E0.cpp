struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
struct Mat { V a, b, c, pos; };
struct Actor { char p00[0x18]; int side, flags; char p20[0x3D0]; char f3F0[0x540]; Actor *f930, *f934; char p938[0xE8]; V pos; };
struct GS { char p[0x10]; int door; };
extern "C" {
extern GS g_GameState;
void Actor_GetPos(Actor *, V *); float Actor_GetYaw(Actor *); float func_08988F74(float); float func_08988E4C(float);
void *func_08961778(void); V *func_088F5B60(void *, int); void func_088FCF98(void *, int, Mat *); Actor *Actor_FindByKind(int); void *func_089617B4(void); int func_0891919C(void *, V *, int, V *);
inline int Id2(const int &side) { int id = 0; switch (side) { case 0: id = g_GameState.door; break; case 1: id = 1; break; } return id; }
V *func_088223E0(Actor *a, int kind, V *out, float x, float y, float z)
{
    V t, p;
    Mat m;
    V found;
    switch (kind) {
    case 0:
        t.x = x; t.y = y; t.z = z;
        *out = t;
        break;
    case 1:
        t.x = x; t.y = y; t.z = z;
        Actor_GetPos(a->f930, &p);
        t += p;
        *out = t;
        break;
    case 2:
        t.x = x; t.y = y; t.z = z;
        Actor_GetPos(a->f934, &p);
        t += p;
        *out = t;
        break;
    case 3: {
        float dist = x;
        t.y = y;
        float ang = z * 0.017453292f;
        ang += Actor_GetYaw(a->f930);
        t.x = func_08988F74(ang) * dist;
        t.z = func_08988E4C(ang) * dist;
        Actor_GetPos(a->f930, &p);
        t += p;
        *out = t;
        break;
    }
    case 4:
        if (a->flags & 0x4000) {
            void *map = func_08961778();
            V *q; int id = Id2(a->side); q = func_088F5B60(map, id);
            if (q) *out = *q;
            else { out->x = 0.0f; out->y = 0.0f; out->z = 0.0f; }
        } else return func_088223E0(a, 3, out, -1.5f, 0.0f, 0.0f);
        break;
    case 5:
        func_088FCF98(a->f3F0, 0, &m);
        Copy(*out, m.pos);
        break;
    case 6: {
        int ok = 0;
        Actor *b = Actor_FindByKind((a->side ^ 1) * 2);
        if (b) {
            if (func_0891919C(func_089617B4(), &b->pos, 2, &found)) {
                Copy(*out, found);
                ok = 1;
            }
        }
        if (!ok) *out = a->pos;
        break;
    }
    }
    return out;
}
}
