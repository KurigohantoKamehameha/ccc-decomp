struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) M { float m[16]; };
struct Cam { int f0; char p[0x15C]; V v[8]; V pl[6]; };
extern "C" { M *Camera_GetProjection(Cam *); M *Camera_GetView(Cam *); void Vfpu_Mat4Mul(M *, M *, M *); M func_08919E88(M *); void func_08998BD4(V4 *, M *, V4 *); void func_088F3B94(V *, V *, V *, V *); }
inline void Set(V &t, float x, float y, float z) { t.x = x; t.y = y; t.z = z; }
inline void Xf(V &o, M *m, const V &a) { V4 r, i; i.x = a.x; i.y = a.y; i.z = a.z; i.w = 1.0f; func_08998BD4(&r, m, &i); if (r.w != 0.0f) { o.x = r.x / r.w; o.y = r.y / r.w; o.z = r.z / r.w; } else { o.x = r.x; o.y = r.y; o.z = r.z; } }
extern "C" void func_088F3620(Cam *c)
{
    if (!(c->f0 & 0x40)) return;
    M m;
    V t;
    V *pt = &t;
    M pr = *Camera_GetProjection(c);
    M vw = *Camera_GetView(c);
    Vfpu_Mat4Mul(&m, &pr, &vw);
    m = func_08919E88(&m);
    Set(t, -1.0f, -1.0f, 0.0f); c->v[0] = t;
    Set(t, 1.0f, -1.0f, 0.0f); c->v[1] = t;
    Set(t, -1.0f, 1.0f, 0.0f); c->v[2] = t;
    Set(t, 1.0f, 1.0f, 0.0f); c->v[3] = t;
    Set(t, -1.0f, -1.0f, 1.0f); c->v[4] = t;
    Set(t, 1.0f, -1.0f, 1.0f); c->v[5] = t;
    Set(t, -1.0f, 1.0f, 1.0f); c->v[6] = t;
    Set(t, 1.0f, 1.0f, 1.0f); c->v[7] = t;
    for (int i = 0; i < 8; i++) Xf(c->v[i], &m, c->v[i]);
    func_088F3B94(&c->pl[0], &c->v[1], &c->v[0], &c->v[2]);
    func_088F3B94(&c->pl[1], &c->v[7], &c->v[6], &c->v[5]);
    func_088F3B94(&c->pl[2], &c->v[6], &c->v[2], &c->v[4]);
    func_088F3B94(&c->pl[3], &c->v[3], &c->v[7], &c->v[5]);
    func_088F3B94(&c->pl[4], &c->v[3], &c->v[2], &c->v[6]);
    func_088F3B94(&c->pl[5], &c->v[0], &c->v[1], &c->v[4]);
    c->f0 &= ~0x40;
}