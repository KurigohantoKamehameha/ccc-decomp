extern "C" { extern int D_08A29758; extern void *D_08A27468; void sceGuStart(int, void *, int); void sceGuDrawBufferList(int, void *, int); void sceGuDepthBuffer(void *, int); void func_0899699C(int); void sceGuTexFilter(int, int); void sceGuTexFunc(int, int); void sceGuScissor(int, int, int, int); void func_08997110(int, int, int, int); void guState_08996E08(int); void sceGuDisable(int, int); void sceGuEnable(int); void func_0899728C(int, int, int, int, void *); void *sceGuGetMemory(int); void func_08996FA8(int); void sceGuDrawArray(int, int, int, void *, void *); void sceGuCopyImage(int, int, int, int, int, int, void *, int, int, int, void *); void sceGuTexSync(void); void func_08997350(void); void sceGuSetAllStatus(int); char *sceGeEdramGetAddr(void); void func_08996DD4(int); void sceGuOffset(int, int); void func_088E2F70(void); void func_0882C4F0(void *, int); void sceGuBlendFunc(int, int, int, unsigned, unsigned); int func_08996A84(void); void sceGuDepthMask(int); void sceGuViewport(int, int, int, int); void func_08996744(int); void sceGuCallList(void *); }
struct Vtx { float u, v; unsigned color; float x, y, z; };
inline char *Back(void) { int second = 0; if (D_08A29758 & 1) second = 1; char *b = 0; if (second) b = (char *)0x44000; return b; }
inline void Pos(Vtx *v, float w, float h) { v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 0.0f; v[1].x = w; v[1].y = 0.0f; v[1].z = 0.0f; v[2].x = 0.0f; v[2].y = h; v[2].z = 0.0f; v[3].x = w; v[3].y = h; v[3].z = 0.0f; }
inline void Uv(Vtx *v, float w, float h) { v[0].u = 0.0f; v[0].v = 0.0f; v[1].u = w; v[1].v = 0.0f; v[2].u = 0.0f; v[2].v = h; v[3].u = w; v[3].v = h; }
inline void Col(Vtx *v, unsigned c) { for (int i = 0; i < 4; i++) v[i].color = c; }
struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
extern "C" { void Vfpu_Vec3Sub(V3 *, const V *, const V *); void Vfpu_Vec3Add(V3 *, const V *, const V *); void Vfpu_Vec3Scale(V3 *, const V *, float); void Vfpu_Vec3Normalize(V3 *, const V *); float Vfpu_Sqrtf(float); }
inline void Copy(V &o, const V3 &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { V3 r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V3 r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
inline void operator*=(V &a, float k) { V n; V *p = &n; Mul(n, a, k); a = n; }
struct Cam { char p[0x2D0]; };
struct R { int flags; void *f4; void *f8; int fC; Cam cam; void *f2E0; void *f2E4; };
struct Mx { char p[0x30]; float x, y, z; };
struct Of { float x, y; };
extern "C" { void func_088FC820(void *, V *, float *); char *func_08961B3C(void); void func_088F2C24(Cam *, V *); void func_088F2C64(Cam *, V *); float func_089895A4(float); void Camera_SetFov(Cam *, float); void func_088F2B38(Cam *, float); void func_088F2B54(Cam *, float); void Camera_ApplyViewport(Cam *); void func_088FC394(void *, void *); void func_088F3320(Cam *); }
extern "C" void func_088F9F74(R *r, Mx *m, unsigned color)
{
    V t;
    V *pt = &t;
    float rad;
    V eye, pos, d, off, dir;
    char *ed = sceGeEdramGetAddr();
    if (!r) return;
    if (!r->f2E4) return;
    if (r->f4) {
        func_088FC820(r->f4, &off, &rad);
        rad *= 0.01f;
        off *= 0.01f;
        rad *= 0.8f;
        off *= 0.8f;
    } else {
        rad = 2.5f;
    }
    pos.x = m->x;
    pos.y = m->y;
    pos.z = m->z;
    pos += off;
    eye = pos;
    dir = *(V *)(func_08961B3C() + 0x10);
    Nrm(t, dir);
    dir = t;
    dir *= rad * 2.0f;
    eye += dir;
    Sub(t, eye, pos);
    d = t;
    float len = Len(d);
    func_088F2C24(&r->cam, &eye);
    func_088F2C64(&r->cam, &pos);
    float nr = len - rad;
    float fr = nr + rad * 2.0f;
    Camera_SetFov(&r->cam, func_089895A4(rad / len) * 2.0f);
    func_088F2B38(&r->cam, nr);
    func_088F2B54(&r->cam, fr);
    Camera_ApplyViewport(&r->cam);
    sceGuViewport(0x750, 0x798, 0x80, 0x40);
    guState_08996E08(1);
    void *mob = r->f4;
    if (mob) func_088FC394(mob, r->f8);
    func_08996744(0);
    sceGuCallList(r->f2E0);
    sceGuEnable(4);
    sceGuDrawBufferList(1, (void *)0xD6000, 0x40);
    sceGuViewport(0x7A8, 0x7CC, 0x40, 0x20);
    sceGuScissor(0, 0, 0x40, 0x20);
    func_0899728C(0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD4000u));
    sceGuBlendFunc(0, 2, 3, 0, 0);
    func_08996DD4(0);
    guState_08996E08(1);
    for (int i = 0; i < 4; i++) {
        Vtx *v = (Vtx *)sceGuGetMemory(0x60);
        Of of[4];
        of[0].x = -0.5f; of[0].y = -0.5f;
        of[1].x = 0.5f; of[1].y = -0.5f;
        of[2].x = -0.5f; of[2].y = 0.5f;
        of[3].x = 0.5f; of[3].y = 0.5f;
        Pos(v, 64.0f, 32.0f);
        for (int j = 0; j < 4; j++) {
            v[j].x += of[i].x;
            v[j].y += of[i].y;
            v[j].color = color;
        }
        Uv(v, 64.0f, 32.0f);
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
    }
    sceGuCopyImage(1, 0, 0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD6000u), 0, 0, 0x40, r->f2E4);
    func_08997350();
    sceGuTexSync();
    sceGuDrawBufferList(1, (void *)0xCC000, 0x80);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuScissor(0, 0, 0x80, 0x40);
    r->flags |= 1;
    func_088F3320(&r->cam);
}