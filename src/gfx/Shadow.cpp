#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/shadow.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/collision.h"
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
#include "game/gu.h"
#include "game/vram.h"
#ifdef CCC_PORT
#include "label.h"
#endif

using namespace vec_ops;

void Shadow_RenderModelStub(Camera *camera)
{
}

void Shadow_DrawTriangle(Vec4 *points, int a, unsigned int color)
{
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * 3);
    int i;
    for (i = 0; i < 3; i++) {
        vertex[i].x = points[i].x;
        vertex[i].y = points[i].y;
        vertex[i].z = points[i].z;
        vertex[i].color = color;
    }
    vertex[0].u = 0.0f;
    vertex[0].v = 0.0f;
    vertex[1].u = 1.0f;
    vertex[1].v = 0.0f;
    vertex[2].u = 1.0f;
    vertex[2].v = 1.0f;
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, 3, 0, vertex);
}

unsigned int *Shadow_WriteAddress(unsigned int *cursor, int highCmd, int lowCmd, unsigned int param, UAddr address)
{
    *cursor++ = (highCmd << 24) | (((address >> 24) & 0xF) << 16) | param;
    *cursor++ = (lowCmd << 24) | (address & 0xFFFFFF);
    return cursor;
}

struct ShadowObj : Shadow {
    ShadowObj() { Camera_Ctor(&camera); }

    static void *operator new(NewSize size) { return Mem_New(size); }
};

void *Shadow_Create(Model *owner)
{
    Vec4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    int fitsInEdram = 0;
    ShadowObj *shadow = new ShadowObj;
    if (!shadow)
        return 0;
    shadow->flags = 0;
    shadow->model = owner;
    shadow->mesh = Model_FindMesh((Addr)owner, "shadowShape");
    shadow->copyList = Shadow_BuildCopyList((Addr)owner);
    if (Size_Align16OrFail(0x4000) < Edram_GetFreeSize())
        fitsInEdram = 1;
    if (fitsInEdram == 1 &&
        (shadow->texture = Edram_New(0x4000, "p:/Game2/Fate/Fate/IePSPlib/Graphic/3D/ie3d_shadow.cpp", 0xB2)) != 0)
        shadow->flags |= SHADOW_TEXTURE_IN_EDRAM;
    else
        shadow->texture = Mem_NewArray(0x4000);
    shadow->camera.left = 0;
    shadow->camera.top = 0;
    Camera_SetWidth(&shadow->camera, 0x80);
    Camera_SetHeight(&shadow->camera, 0x40);
    Camera_SetUp(&shadow->camera, (const Vec3W *)&up);
    return shadow;
}

void Shadow_Delete(Shadow *shadow)
{
    if (shadow->texture) {
        if (shadow->flags & SHADOW_TEXTURE_IN_EDRAM)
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
    g_ShadowSavedState = (Addr)sceGuGetAllStatus();
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)VRAM_WORK, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    sceGuClearColor(0);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_BLEND);
    sceGuDisable(GU_DITHER);
    sceGuDisable(GU_ALPHA_TEST);
    sceGuDisable(GU_FOG);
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
        buf = (void *)VRAM_FRAME1;
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)buf, 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuViewport(0x620, 0x6F0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)VRAM_DEPTH, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuSetAllStatus((void *)AS_POINTER(g_ShadowSavedState));
}

void Shadow_BeginDraw(void *arg)
{
    g_ShadowSavedState = (Addr)sceGuGetAllStatus();
    sceGuEnable(GU_DEPTH_TEST);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuShadeModel(0);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_ALPHA_TEST);
    sceGuEnable(GU_BLEND);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DITHER);
    sceGuDisable(GU_FOG);
    sceGuDepthMask(1);
    sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, 0xffffffff);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuTexMapMode(1, 0, 0);
    sceGuTexProjMapMode(0);
    sceGuAmbient((int *)0xff9b9b9b);
}

void Shadow_EndDraw(void *arg)
{
    sceGuDepthMask(0);
    sceGuTexMapMode(0, 0, 0);
    sceGuSetAllStatus((void *)AS_POINTER(g_ShadowSavedState));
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

struct ShadowView {
    char p[0x30];
    float x, y, z;
};

void Shadow_RenderModel(Shadow *shadow, ShadowView *actor, unsigned int color)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    float radius;
    Vec3WA eye, pos, diff, offset, dir;
    char *edram = (char *)sceGeEdramGetAddr();
    if (!shadow)
        return;
    if (!shadow->texture)
        return;
    if (shadow->model) {
        Model_GetBoundSphere((Model *)shadow->model, (Vec3 *)&offset, &radius);
        radius *= 0.01f;
        offset *= 0.01f;
        radius *= 0.8f;
        offset *= 0.8f;
    } else {
        radius = 2.5f;
    }
    pos.x = actor->x;
    pos.y = actor->y;
    pos.z = actor->z;
    pos += offset;
    eye = pos;
    dir = BgField_GetLight()->direction;
    Normalize(t, dir);
    dir = t;
    dir *= radius * 2.0f;
    eye += dir;
    Sub(t, eye, pos);
    diff = t;
    float dist = Length(diff);
    Camera_SetEye(&shadow->camera, (const Vec3W *)&eye);
    Camera_SetTarget(&shadow->camera, (const Vec3W *)&pos);
    float zNear = dist - radius;
    float zFar = zNear + radius * 2.0f;
    Camera_SetFov(&shadow->camera, asinf(radius / dist) * 2.0f);
    Camera_SetNear(&shadow->camera, zNear);
    Camera_SetFar(&shadow->camera, zFar);
    Camera_ApplyViewport(&shadow->camera);
    sceGuViewport(0x750, 0x798, 0x80, 0x40);
    sceGuClear(GU_CLEAR_COLOR);
    void *model = shadow->model;
    if (model)
        Model_DrawMesh(model, shadow->mesh);
    sceGuCallMode(0);
    sceGuCallList(shadow->copyList);
    sceGuEnable(GU_BLEND);
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)0xD6000, 0x40);
    sceGuViewport(0x7A8, 0x7CC, 0x40, 0x20);
    sceGuScissor(0, 0, 0x40, 0x20);
    sceGuTexImage(0, 0x40, 0x20, 0x40, (char *)((UAddr)edram + 0xD4000u));
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuClearColor(0);
    sceGuClear(GU_CLEAR_COLOR);
    for (int i = 0; i < 4; i++) {
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 offsets[4];
        offsets[0].x = -0.5f;
        offsets[0].y = -0.5f;
        offsets[1].x = 0.5f;
        offsets[1].y = -0.5f;
        offsets[2].x = -0.5f;
        offsets[2].y = 0.5f;
        offsets[3].x = 0.5f;
        offsets[3].y = 0.5f;
        SetPos(vertex, 64.0f, 32.0f);
        for (int j = 0; j < 4; j++) {
            vertex[j].x += offsets[i].x;
            vertex[j].y += offsets[i].y;
            vertex[j].color = color;
        }
        SetUv(vertex, 64.0f, 32.0f);
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
    }
    sceGuCopyImage(
        GU_FORMAT_5551, 0, 0, 0x40, 0x20, 0x40, (char *)((UAddr)edram + 0xD6000u), 0, 0, 0x40, shadow->texture);
    sceGuTexFlush();
    sceGuTexSync();
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)VRAM_WORK, 0x80);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuScissor(0, 0, 0x80, 0x40);
    shadow->flags |= SHADOW_RENDERED;
    Shadow_RenderModelStub(&shadow->camera);
}

typedef struct Cell {
    int n;
    REF(int) idx;
} Cell;

typedef struct Off {
    int x, z;
} Off;

extern "C" {
extern Off g_ShadowCellOffsets[21];
}

void Shadow_DrawOnGround(Shadow *shadow, CollisionMesh *collisionMesh, int *seen, Addr unused, void *actor, float alpha)
{
    Vec3WA v[3];
    Mat4A matrix;
    Mat4A bias;
    Vec3WA *vertices = collisionMesh->vertices;
    int gridX, gridZ;
    int i, k;
    if (shadow->texture) {
        Mat4A *proj;
        Vfpu_Mat4Identity(&bias);
        bias.m[0] = 0.5f;
        bias.m[5] = -0.5f;
        bias.m[8] = 0.5f;
        bias.m[9] = 0.5f;
        proj = (Mat4A *)Camera_GetProjection(&shadow->camera);
        Mat4A *view = (Mat4A *)Camera_GetView(&shadow->camera);
        Vfpu_Mat4Mul(&matrix, proj, view);
        Vfpu_Mat4Mul(&matrix, &bias, &matrix);
        sceGuSetMatrix(GU_MATRIX_TEXTURE, &matrix);
        Vfpu_Mat4Identity(&matrix);
        sceGuSetMatrix(GU_MATRIX_WORLD, &matrix);
        sceGuTexImage(0, 0x40, 0x20, 0x40, shadow->texture);
        int px = (int)((ShadowView *)actor)->x;
        int pz = (int)((ShadowView *)actor)->z;
        gridX = (int)((float)px - collisionMesh->originX);
        gridZ = (int)((float)pz - collisionMesh->originZ);
        for (i = 0; i < 21; i++) {
            int x = gridX + g_ShadowCellOffsets[i].x;
            int z;
            Cell *cell;
            if (x < 0)
                continue;
            if (x > collisionMesh->width - 1)
                continue;
            z = gridZ + g_ShadowCellOffsets[i].z;
            if (z < 0)
                continue;
            if (z > collisionMesh->depth - 1)
                continue;
            cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gridX + g_ShadowCellOffsets[i].x];
            for (k = 0; k < cell->n; k++)
                seen[cell->idx[k]] = 0;
        }
        {
            for (i = 0; i < 21; i++) {
                int x = gridX + g_ShadowCellOffsets[i].x;
                int z;
                Cell *cell;
                if (x < 0)
                    continue;
                if (x > collisionMesh->width - 1)
                    continue;
                z = gridZ + g_ShadowCellOffsets[i].z;
                if (z < 0)
                    continue;
                if (z > collisionMesh->depth - 1)
                    continue;
                cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gridX + g_ShadowCellOffsets[i].x];
                for (k = 0; k < cell->n; k++) {
                    int triIndex = cell->idx[k];
                    CollisionTriangle *triangle = &((CollisionTriangle *)collisionMesh->triangles)[triIndex];
                    if (seen[triIndex] == 0) {
                        int color;
                        seen[triIndex] = 1;
                        v[0] = vertices[triangle->vertices[2]];
                        v[1] = vertices[triangle->vertices[1]];
                        v[2] = vertices[triangle->vertices[0]];
                        v[0].y += 0.01f;
                        v[1].y += 0.01f;
                        v[2].y += 0.01f;
                        color = BgField_GetLight()->shadowColor;
#ifdef CCC_PORT
                        // The same piece of the ground with the same shadow on it
                        Label_Shapes((const void *)(UAddr)((unsigned int)(UAddr)shadow * 31 + triIndex * 16), 0);
#endif
                        Shadow_DrawTriangle((Vec4 *)v, -1,
                            ((int)(alpha * 255.0f) & 0xFF) << 24 | (color >> 16 & 0xFF) << 16 |
                                (color >> 8 & 0xFF) << 8 | (color & 0xFF));
                    }
                }
            }
        }
#ifdef CCC_PORT
        Label_Shapes(0, 0);
#endif
    }
}

static inline int ilog2(int x)
{
    return 31 - __builtin_allegrex_clz(x);
}

void *Shadow_BuildCopyList(Addr arg0)
{
    UAddr edram = (UAddr)sceGeEdramGetAddr();
    unsigned int size = 0xA8;
    unsigned int *cmdBuf = (unsigned int *)Mem_NewArray(size);
    unsigned int *cursor = cmdBuf;
    TexColorVertex *vtx = (TexColorVertex *)((char *)cmdBuf + 0x48);
    *cursor++ = 0xD2000001;
    cursor = Shadow_WriteAddress(cursor, 0x9D, 0x9C, 0x40, 0xD4000);
    *cursor++ = 0x1D000000;
    *cursor++ = 0xC6000101;
    *cursor++ = 0xC9010000;
    *cursor++ = 0xC2000000;
    *cursor++ = 0xC3000001;
    *cursor++ = 0xCB000000;
    *cursor++ = 0x1E000001;
    int logWidth = ilog2(0x80);
    int logHeight = ilog2(0x40);
    cursor = Shadow_WriteAddress(cursor, 0xA8, 0xA0, 0x80, edram + VRAM_WORK);
    *cursor++ = 0xB8000000 | (logHeight << 8) | logWidth;
    *cursor++ = 0x1280019F;
    cursor = Shadow_WriteAddress(cursor, 0x10, 1, 0, (UAddr)vtx);
    *cursor++ = 0x04040004;
    *cursor++ = 0x0B000000;
    vtx[0].x = 0.0f;
    vtx[0].y = 0.0f;
    vtx[0].z = 0.0f;
    vtx[1].x = 64.0f;
    vtx[1].y = 0.0f;
    vtx[1].z = 0.0f;
    vtx[2].x = 0.0f;
    vtx[2].y = 32.0f;
    vtx[2].z = 0.0f;
    vtx[3].x = 64.0f;
    vtx[3].y = 32.0f;
    vtx[3].z = 0.0f;
    for (int i = 0; i < 4; i++) {
        vtx[i].color = -1;
    }
    vtx[0].u = 0.0f;
    vtx[0].v = 0.0f;
    vtx[1].u = 128.0f;
    vtx[1].v = 0.0f;
    vtx[2].u = 0.0f;
    vtx[2].v = 64.0f;
    vtx[3].u = 128.0f;
    vtx[3].v = 64.0f;
    sceKernelDcacheWritebackRange(cmdBuf, size);
    return cmdBuf;
}
