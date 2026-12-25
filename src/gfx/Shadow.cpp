#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/shadow.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/edram_funcs.h"
#include "game/frame_globals.h"
#include "game/game_camera_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"
#include "game/shadow_funcs.h"
#include "game/shadow_globals.h"
#include "game/size_funcs.h"
#include "game/stl.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern char D_089BE4D8[];
extern char D_089BE4E4[];
char *sceGeEdramGetAddr(void);
}

void Shadow_RenderModelStub(Camera *camera)
{
}

void Shadow_DrawTriangle(Vec4 *p, int a, unsigned int color)
{
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * 3);
    int i;
    for (i = 0; i < 3; i++) {
        vertex[i].x = p[i].x;
        vertex[i].y = p[i].y;
        vertex[i].z = p[i].z;
        vertex[i].color = color;
    }
    vertex[0].u = 0.0f;
    vertex[0].v = 0.0f;
    vertex[1].u = 1.0f;
    vertex[1].v = 0.0f;
    vertex[2].u = 1.0f;
    vertex[2].v = 1.0f;
    sceGuDrawArray(4, (void *)0x19F, 3, 0, vertex);
}

unsigned int *Shadow_WriteAddress(unsigned int *p, int a, int b, int c, unsigned int d)
{
    *p++ = (a << 24) | (((d >> 24) & 0xF) << 16) | c;
    *p++ = (b << 24) | (d & 0xFFFFFF);
    return p;
}

struct CameraHead {
    int dirty;
    int left;
    int top;
};

struct Fx {
    unsigned int flags;
    int model;
    int mesh;
    int pad;
    CameraHead camera;
    char pad1C[0x2E0 - 0x1C];
    int copyList;
    void *texture;
    char pad2E8[8];

    Fx() { Camera_Ctor((Camera *)&camera); }
};

void *Shadow_Create(Model *owner)
{
    Vec4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    int big = 0;
    Fx *fx = new Fx;
    if (!fx)
        return 0;
    fx->flags = 0;
    fx->model = (int)owner;
    fx->mesh = (int)Model_FindMesh((int)owner, D_089BE4D8);
    fx->copyList = (int)Shadow_BuildCopyList((int)owner);
    if (Size_Align16OrFail(0x4000) < Edram_GetFreeSize())
        big = 1;
    if (big == 1 && (fx->texture = Edram_New(0x4000, D_089BE4E4, 0xB2)) != 0)
        fx->flags |= 2;
    else
        fx->texture = Mem_NewArray(0x4000);
    fx->camera.left = 0;
    fx->camera.top = 0;
    Camera_SetWidth((Camera *)&fx->camera, 0x80);
    Camera_SetHeight((Camera *)&fx->camera, 0x40);
    Camera_SetUp((Camera *)&fx->camera, (const Vec3W *)&up);
    return fx;
}

void Shadow_Delete(Shadow *shadow)
{
    if (shadow->texture) {
        if (shadow->flags & 2)
            Edram_Delete(shadow->texture);
        else
            Mem_FreeHeap3(shadow->texture);
    }
    if (shadow->copyList)
        Mem_FreeHeap3(shadow->copyList);
    if (shadow) {
        Camera_Dtor(((char *)&shadow->camera), 2);
        Mem_Free(shadow);
    }
}

void Shadow_BeginPass(void)
{
    g_ShadowSavedState = (int)sceGuGetAllStatus();
    sceGuDrawBufferList((void *)1, (int *)0xCC000, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    sceGuClearColor(0);
    sceGuDisable(1);
    sceGuDisable(4);
    sceGuDisable(6);
    sceGuDisable(0);
    sceGuDisable(7);
    sceGuAmbient((int *)0xFF9B9B9B);
}

void Shadow_EndPass(void)
{
    int second = 0;
    void *buf;
    if (g_FrameIndex & 1)
        second = 1;
    buf = 0;
    if (second)
        buf = (void *)0x44000;
    sceGuDrawBufferList((void *)1, (int *)buf, 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuViewport(0x620, 0x6F0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuSetAllStatus((void *)g_ShadowSavedState);
}

void Shadow_BeginDraw(void *arg)
{
    g_ShadowSavedState = (int)sceGuGetAllStatus();
    sceGuEnable(1);
    sceGuTexFilter(1, 1);
    sceGuShadeModel(0);
    sceGuTexWrap(1, 1);
    sceGuEnable(0);
    sceGuEnable(4);
    sceGuDisable(5);
    sceGuDisable(6);
    sceGuDisable(7);
    sceGuDepthMask(1);
    sceGuBlendFunc(2, 2, 10, 0, 0xffffffff);
    sceGuTexFunc(0, 0);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexMapMode(1, 0, 0);
    sceGuTexProjMapMode(0);
    sceGuAmbient((int *)0xff9b9b9b);
}

void Shadow_EndDraw(void *arg)
{
    sceGuDepthMask(0);
    sceGuTexMapMode(0, 0, 0);
    sceGuSetAllStatus((void *)g_ShadowSavedState);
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

inline void SetPos(TexColorVertex *vertex, float w, float h)
{
    vertex[0].x = 0.0f;
    vertex[0].y = 0.0f;
    vertex[0].z = 0.0f;
    vertex[1].x = w;
    vertex[1].y = 0.0f;
    vertex[1].z = 0.0f;
    vertex[2].x = 0.0f;
    vertex[2].y = h;
    vertex[2].z = 0.0f;
    vertex[3].x = w;
    vertex[3].y = h;
    vertex[3].z = 0.0f;
}

inline void SetUv(TexColorVertex *vertex, float w, float h)
{
    vertex[0].u = 0.0f;
    vertex[0].v = 0.0f;
    vertex[1].u = w;
    vertex[1].v = 0.0f;
    vertex[2].u = 0.0f;
    vertex[2].v = h;
    vertex[3].u = w;
    vertex[3].v = h;
}

inline void Col(TexColorVertex *vertex, unsigned c)
{
    for (int i = 0; i < 4; i++)
        vertex[i].color = c;
}

struct ShadowView {
    char p[0x30];
    float x, y, z;
};

void Shadow_RenderModel(Shadow *shadow, ShadowView *m, unsigned int color)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    float rad;
    Vec3WA eye, pos, d, off, dir;
    char *ed = sceGeEdramGetAddr();
    if (!shadow)
        return;
    if (!shadow->texture)
        return;
    if (shadow->model) {
        Model_GetBoundSphere((Model *)shadow->model, (Vec3 *)&off, &rad);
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
    dir = BgField_GetLight()->direction;
    Normalize(t, dir);
    dir = t;
    dir *= rad * 2.0f;
    eye += dir;
    Sub(t, eye, pos);
    d = t;
    float len = Length(d);
    Camera_SetEye(&shadow->camera, (const Vec3W *)&eye);
    Camera_SetTarget(&shadow->camera, (const Vec3W *)&pos);
    float nr = len - rad;
    float fr = nr + rad * 2.0f;
    Camera_SetFov(&shadow->camera, asinf(rad / len) * 2.0f);
    Camera_SetNear(&shadow->camera, nr);
    Camera_SetFar(&shadow->camera, fr);
    Camera_ApplyViewport(&shadow->camera);
    sceGuViewport(0x750, 0x798, 0x80, 0x40);
    sceGuClear(1);
    void *mob = shadow->model;
    if (mob)
        Model_DrawMesh(mob, shadow->mesh);
    sceGuCallMode(0);
    sceGuCallList(shadow->copyList);
    sceGuEnable(4);
    sceGuDrawBufferList((void *)1, (int *)0xD6000, 0x40);
    sceGuViewport(0x7A8, 0x7CC, 0x40, 0x20);
    sceGuScissor(0, 0, 0x40, 0x20);
    sceGuTexImage(0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD4000u));
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuClearColor(0);
    sceGuClear(1);
    for (int i = 0; i < 4; i++) {
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 of[4];
        of[0].x = -0.5f;
        of[0].y = -0.5f;
        of[1].x = 0.5f;
        of[1].y = -0.5f;
        of[2].x = -0.5f;
        of[2].y = 0.5f;
        of[3].x = 0.5f;
        of[3].y = 0.5f;
        SetPos(vertex, 64.0f, 32.0f);
        for (int j = 0; j < 4; j++) {
            vertex[j].x += of[i].x;
            vertex[j].y += of[i].y;
            vertex[j].color = color;
        }
        SetUv(vertex, 64.0f, 32.0f);
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
    }
    sceGuCopyImage(1, 0, 0, 0x40, 0x20, 0x40, (char *)((unsigned)ed + 0xD6000u), 0, 0, 0x40, shadow->texture);
    sceGuTexFlush();
    sceGuTexSync();
    sceGuDrawBufferList((void *)1, (int *)0xCC000, 0x80);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuScissor(0, 0, 0x80, 0x40);
    shadow->flags |= 1;
    Shadow_RenderModelStub(&shadow->camera);
}
