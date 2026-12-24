#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/camera.h"
#include "game/shadow.h"
extern "C" {
extern int g_FrameIndex;
extern void *g_Camera;
void sceGuStart(int, void *, int);
void sceGuDrawBufferList(int, void *, int);
void sceGuDepthBuffer(void *, int);
void sceGuDisable(int);
void sceGuTexFilter(int, int);
void sceGuTexFunc(int, int);
void sceGuScissor(int, int, int, int);
void sceGuTexMode(int, int, int, int);
void sceGuClear(int);
void sceGuSetStatus(int, int);
void sceGuEnable(int);
void sceGuTexImage(int, int, int, int, void *);
void *sceGuGetMemory(int);
void sceGuColor(int);
void sceGuDrawArray(int, int, int, void *, void *);
void sceGuCopyImage(int, int, int, int, int, int, void *, int, int, int, void *);
void sceGuTexSync(void);
void sceGuTexFlush(void);
void sceGuSetAllStatus(int);
char *sceGeEdramGetAddr(void);
void sceGuClearColor(int);
void sceGuOffset(int, int);
void Gfx_ResetState(void);
void GameCamera_ApplyViewport(void *, int);
void sceGuBlendFunc(int, int, int, unsigned, unsigned);
int sceGuGetAllStatus(void);
void sceGuDepthMask(int);
void sceGuViewport(int, int, int, int);
void sceGuCallMode(int);
void sceGuCallList(void *);
}

inline char *Back(void)
{
    int second = 0;
    if (g_FrameIndex & 1)
        second = 1;
    char *b = 0;
    if (second)
        b = (char *)0x44000;
    return b;
}

inline void Pos(TexColorVertex *v, float w, float h)
{
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.0f;
    v[1].x = w;
    v[1].y = 0.0f;
    v[1].z = 0.0f;
    v[2].x = 0.0f;
    v[2].y = h;
    v[2].z = 0.0f;
    v[3].x = w;
    v[3].y = h;
    v[3].z = 0.0f;
}

inline void Uv(TexColorVertex *v, float w, float h)
{
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = w;
    v[1].v = 0.0f;
    v[2].u = 0.0f;
    v[2].v = h;
    v[3].u = w;
    v[3].v = h;
}

inline void Col(TexColorVertex *v, unsigned c)
{
    for (int i = 0; i < 4; i++)
        v[i].color = c;
}

extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3A *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3A *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3A *, const Vec3WA *);
float Vfpu_Sqrtf(float);
}

inline void Copy(Vec3WA &o, const Vec3A &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3A r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    Vec3A r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline float Len(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline void operator+=(Vec3WA &a, const Vec3WA &b)
{
    Vec3WA n;
    Vec3WA *p = &n;
    Add(n, a, b);
    a = n;
}

inline void operator*=(Vec3WA &a, float k)
{
    Vec3WA n;
    Vec3WA *p = &n;
    Mul(n, a, k);
    a = n;
}

struct Mx {
    char p[0x30];
    float x, y, z;
};

extern "C" {
void Model_GetBoundSphere(void *, Vec3WA *, float *);
char *BgField_GetLight(void);
void Camera_SetEye(Camera *, Vec3WA *);
void Camera_SetTarget(Camera *, Vec3WA *);
float asinf(float);
void Camera_SetFov(Camera *, float);
void Camera_SetNear(Camera *, float);
void Camera_SetFar(Camera *, float);
void Camera_ApplyViewport(Camera *);
void Model_DrawMesh(void *, void *);
void Shadow_RenderModelStub(Camera *);
}

extern "C" void Shadow_RenderModel(Shadow *r, Mx *m, unsigned int color)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    float rad;
    Vec3WA eye, pos, d, off, dir;
    char *ed = sceGeEdramGetAddr();
    if (!r)
        return;
    if (!r->texture)
        return;
    if (r->model) {
        Model_GetBoundSphere(r->model, &off, &rad);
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
    dir = *(Vec3WA *)(BgField_GetLight() + 0x10);
    Nrm(t, dir);
    dir = t;
    dir *= rad * 2.0f;
    eye += dir;
    Sub(t, eye, pos);
    d = t;
    float len = Len(d);
    Camera_SetEye(&r->camera, &eye);
    Camera_SetTarget(&r->camera, &pos);
    float nr = len - rad;
    float fr = nr + rad * 2.0f;
    Camera_SetFov(&r->camera, asinf(rad / len) * 2.0f);
    Camera_SetNear(&r->camera, nr);
    Camera_SetFar(&r->camera, fr);
    Camera_ApplyViewport(&r->camera);
    sceGuViewport(0x750, 0x798, 0x80, 0x40);
    sceGuClear(1);
    void *mob = r->model;
    if (mob)
        Model_DrawMesh(mob, r->mesh);
    sceGuCallMode(0);
    sceGuCallList(r->copyList);
    sceGuEnable(4);
    sceGuDrawBufferList(1, (void *)0xD6000, 0x40);
    sceGuViewport(0x7A8, 0x7CC, 0x40, 0x20);
    sceGuScissor(0, 0, 0x40, 0x20);
    sceGuTexImage(0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD4000u));
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuClearColor(0);
    sceGuClear(1);
    for (int i = 0; i < 4; i++) {
        TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 of[4];
        of[0].x = -0.5f;
        of[0].y = -0.5f;
        of[1].x = 0.5f;
        of[1].y = -0.5f;
        of[2].x = -0.5f;
        of[2].y = 0.5f;
        of[3].x = 0.5f;
        of[3].y = 0.5f;
        Pos(v, 64.0f, 32.0f);
        for (int j = 0; j < 4; j++) {
            v[j].x += of[i].x;
            v[j].y += of[i].y;
            v[j].color = color;
        }
        Uv(v, 64.0f, 32.0f);
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
    }
    sceGuCopyImage(1, 0, 0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD6000u), 0, 0, 0x40, r->texture);
    sceGuTexFlush();
    sceGuTexSync();
    sceGuDrawBufferList(1, (void *)0xCC000, 0x80);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuScissor(0, 0, 0x80, 0x40);
    r->flags |= 1;
    Shadow_RenderModelStub(&r->camera);
}