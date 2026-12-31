#include "game/addr.h"
#include "game/effect_globals.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_work.h"
#include "game/frame_globals.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/screen_break_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/zoom_blur.h"
#include "game/force_inline.h"
#include "game/gu.h"
#include "game/vram.h"

extern "C" {
extern int g_NoiseGlyphColors[4][256];
}

char *EffectScreen_GetDrawBuffer(void)
{
    char *buffer = (char *)sceGeEdramGetAddr();
    if (!(g_FrameIndex & 1))
        buffer += VRAM_FRAME1;
    return buffer;
}

char *EffectScreen_GetShownBuffer(void)
{
    char *buffer = (char *)sceGeEdramGetAddr();
    if (g_FrameIndex & 1)
        buffer += VRAM_FRAME1;
    return buffer;
}

typedef struct Vtx {
    int color;
    short x, y, z, w;
} Vtx;

void EffectScreen_DrawNoise(unsigned char alpha)
{
    int x = 0, y = 0;
    int i, j, k;
    for (x = 0, i = 0; i < 30; i++, x += 16) {
        for (y = 0, j = 0; j < 17; j++, y += 16) {
            int glyph = Random_Next() & 3;
            Vtx *vertex = (Vtx *)sceGuGetMemory(0xC0);
            int count = 0;
            for (k = 0; k < 256; k++) {
                int color = g_NoiseGlyphColors[glyph][k];
                if (color) {
                    vertex[count].color = alpha << 24 | color;
                    vertex[count].x = x + k % 16;
                    vertex[count].y = y + k / 16;
                    vertex[count].z = 0;
                    count++;
                }
            }
            sceGuDrawArrayN(
                GU_POINTS, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_COLOR | GU_VERTEX_POS16), 1, 0x10, 0, vertex);
        }
    }
}

Addr EffectScreen_Init(void)
{
    sceVfpuMemset((unsigned char *)&g_EffectWorkBuffer, 0, sizeof(EffectWork));
    (*(int *)&g_ScreenBreak) = 0;
    Addr screenBreak = (Addr)EffectHeap_New(0xBE80);
    (*(int *)&g_ScreenBreak) = screenBreak;
    return screenBreak;
}

void EffectScreen_SetWorkBuffer(Addr buffer)
{
    g_EffectWorkBuffer.buffer = (void *)buffer;
}

void EffectScreen_UseDrawBuffer(void)
{
    EffectScreen_SetDrawTexture(0x200, 0x200, 0x200);
}

void EffectScreen_SetDrawTexture(int width, int height, int stride)
{
    Addr buffer = (Addr)EffectScreen_GetDrawBuffer();
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuTexImage(0, width, height, stride, (const void *)buffer);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}

void EffectScreen_UseShownBuffer(void)
{
    EffectScreen_SetShownTexture(0x200, 0x200, 0x200);
}

void EffectScreen_SetShownTexture(int width, int height, int stride)
{
    Addr buffer = (Addr)EffectScreen_GetShownBuffer();
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuTexImage(0, width, height, stride, (const void *)buffer);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline int Ceil(float f)
{
    if (f - (float)(int)f != 0.0f)
        f += 1.0f;
    return (int)f;
}

static inline void Setup(void)
{
    Mat44A proj, view, world;
    Vec3WA at, eye, up;
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
    Vfpu_Mat4Identity(&view);
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &view);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(GU_MATRIX_WORLD, &world);
}

#define VTX(q, a, b, c, d)                                                                                             \
    a = MIN(MAX(a, 0.0f), 1.0f);                                                                                       \
    b = MIN(MAX(b, 0.0f), 1.0f);                                                                                       \
    (q)->u = a;                                                                                                        \
    (q)->v = b;                                                                                                        \
    (q)->x = c;                                                                                                        \
    (q)->y = d;                                                                                                        \
    (q)->z = 0.0f;                                                                                                     \
    n++;                                                                                                               \
    q++

void EffectScreen_DrawDistortion(Vec3 origin, Vec3 scale, int color, int arg3)
{
    float px, py, wx, wy, w, h, cx, cy, xs, ys, t, r, u, tv, x, y;
    int ny, n;
    TexVertex *vertex, *q;
    Setup();
    sceGuTexOffset(0.0f, 0.0f);
    w = 512.0f;
    h = w;
    wx = scale.x;
    wy = scale.y;
    cx = w * 0.5f;
    t = h / wx;
    px = origin.x;
    cy = h * 0.5f;
    xs = h * wx / h;
    py = origin.y;
    ys = h * wy / h;
    n = Ceil(t) * 2 + 2;
    ny = Ceil(w / xs);
    vertex = (TexVertex *)sceGuGetMemory((n + ny * 2) * sizeof(TexVertex));
    vertex->u = px / w;
    vertex->v = py / w;
    vertex->x = px;
    vertex->y = py;
    vertex->z = 0.0f;
    n = 1;
    q = vertex + 1;
    for (t = 0.0f; t < w; t += wx) {
        r = Random_Float01();
        u = t / w - r * wy * ((t - vertex->x) / cx);
        tv = 1.0f - r * ys * ((w - vertex->y) / cy);
        VTX(q, u, tv, t, h);
    }
    for (t = 0.0f; t < h; t += xs) {
        r = Random_Float01();
        tv = 1.0f - t / h;
        u = 1.0f - r * wy * ((w - vertex->x) / cx);
        y = h - t;
        tv -= r * ys * ((y - vertex->y) / cy);
        VTX(q, u, tv, w, y);
    }
    for (t = 0.0f; t < w; t += wx) {
        r = Random_Float01();
        x = w - t;
        u = 1.0f - t / w - r * wy * ((x - vertex->x) / cx);
        tv = 0.0f;
        tv += r * ys * vertex->y / cy;
        VTX(q, u, tv, x, 0.0f);
    }
    for (t = 0.0f; t < h; t += xs) {
        r = Random_Float01();
        u = 0.0f;
        u += r * wy * px / cx;
        tv = t / w - r * ys * ((t - py) / cy);
        VTX(q, u, tv, 0.0f, t);
    }
    q->u = vertex[1].u;
    q->v = vertex[1].v;
    q->x = vertex[1].x;
    q->y = vertex[1].y;
    q->z = vertex[1].z;
    n++;
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_BLEND);
    sceGuEnable(GU_TEXTURE);
    sceGuColor(color);
    sceGuDrawArray(GU_TRIANGLE_FAN, (void *)(GU_VERTEX_UV | GU_VERTEX_POS), n, 0, vertex);
}

typedef struct Arg {
    int r, g, b, a;
    Vec3 pos;
    float zoom;
    float amount;
} Arg;

#define DrawKind9VTX(q, a_, b_, c, d)                                                                                  \
    a_ = MIN(MAX(a_, 0.0f), 1.0f);                                                                                     \
    b_ = MIN(MAX(b_, 0.0f), 1.0f);                                                                                     \
    (q)->u = a_;                                                                                                       \
    (q)->v = b_;                                                                                                       \
    (q)->x = c;                                                                                                        \
    (q)->y = d;                                                                                                        \
    (q)->z = 0.0f;                                                                                                     \
    (q)->color = (int)((a) << 24 | b << 16 | g << 8 | r);                                                              \
    n++;                                                                                                               \
    q++

static inline void SetVec3(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

static inline void SetVertexPos(TexColorVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static inline void SetVertexUv(TexColorVertex *vertex, float a, float b)
{
    vertex->u = a;
    vertex->v = b;
}

#define COL ((int)(alpha << 24 | b << 16 | g << 8 | r))

FORCE_INLINE void ClampStartScale(ZoomBlur *zoomBlur)
{
    if (zoomBlur->startScaleX > 1.0f) {
        zoomBlur->startScaleX = 1.0f;
    } else if (zoomBlur->startScaleX < 0.0f) {
        zoomBlur->startScaleX = 0.0f;
    }
    if (zoomBlur->startScaleY > 1.0f) {
        zoomBlur->startScaleY = 1.0f;
    } else if (zoomBlur->startScaleY < 0.0f) {
        zoomBlur->startScaleY = 0.0f;
    }
}

FORCE_INLINE void SetBlurState(ZoomBlur *zoomBlur)
{
    sceGuEnable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuTexScale(zoomBlur->textureScale, zoomBlur->textureScale);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_TEXTURE);
    sceGuDepthMask(1);
    EffectScreen_SetWorkTexture(0x100, 0x80);
}

FORCE_INLINE void SetScreenMatrices(Mat44A &proj, Mat44A &view, Mat44A &world, Vec3WA &at, Vec3WA &eye, Vec3WA &up)
{
    SetVec3(&at, 0.0f, 0.0f, 0.0f);
    SetVec3(&eye, 0.0f, 0.0f, 1.0f);
    SetVec3(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
    Vfpu_Mat4Identity(&view);
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &view);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(GU_MATRIX_WORLD, &world);
}

void EffectScreen_DrawZoomBlur(ZoomBlur *zoomBlur)
{
    Mat44A proj, view, world;
    Vec3WA at, eye, up;
    void *status = sceGuGetAllStatus();
    int i, j, n, stripCount, step;
    float sx, sy, dx, dy;
    SetScreenMatrices(proj, view, world, at, eye, up);
    SetBlurState(zoomBlur);
    ClampStartScale(zoomBlur);
    int a0 = zoomBlur->alphaStart, a1 = zoomBlur->alphaEnd, r = zoomBlur->red, g = zoomBlur->green, b = zoomBlur->blue;
    int a = zoomBlur->alpha;
    a0 = (int)(a0 * ((float)a / 255.0f));
    a1 = (int)(a1 * ((float)a / 255.0f));
    step = 0;
    dx = 0.0f;
    dy = dx;
    n = zoomBlur->count - 1;
    if (n > 0) {
        step = (a1 - a0) / n;
        dx = (1.0f - zoomBlur->startScaleX) / n;
        dy = (1.0f - zoomBlur->startScaleY) / n;
    }
    sx = zoomBlur->startScaleX;
    sy = zoomBlur->startScaleY;
    for (i = 0; i < zoomBlur->count; i++) {
        // Original bug: starts at the full alpha instead of the scaled alphaStart.
        int alpha = a + i * step;
        float zx = sx + i * dx, zy = sy + i * dy;
        float w = 480.0f, h = 272.0f;
        w *= zx;
        h *= zy;
        float x0 = w * -0.5f, y0 = h * -0.5f, x1 = w * 0.5f, y1 = h * 0.5f;
        x0 = x0 * zoomBlur->scaleX;
        y0 = y0 * zoomBlur->scaleY;
        x1 = x1 * zoomBlur->scaleX;
        y1 = y1 * zoomBlur->scaleY;
        x0 += 240.0f;
        y0 += 136.0f;
        x1 += 240.0f;
        y1 += 136.0f;
        x0 += zoomBlur->offsetX;
        y0 += zoomBlur->offsetY;
        x1 += zoomBlur->offsetX;
        y1 += zoomBlur->offsetY;
        float span = x1 - x0;
        TexColorVertex *vertex;
        stripCount = ceilf(span * 0.015625f);
        n = stripCount * 4;
        if (n >= 4) {
            if (n == 4) {
                vertex = (TexColorVertex *)sceGuGetMemory(0x30);
                SetVertexPos(&vertex[0], x0, y0, 0.0f);
                SetVertexUv(&vertex[0], 0.0f, 0.0f);
                vertex[0].color = COL;
                TexColorVertex *second = vertex + 1;
                SetVertexPos(second, x1, y1, 0.0f);
                SetVertexUv(second, 256.0f, 128.0f);
                second->color = COL;
                sceGuDrawArray(GU_SPRITES, (void *)GU_VERTEX_TEXTURED_SCREEN, 2, 0, vertex);
            } else {
                float du, dw;
                vertex = (TexColorVertex *)sceGuGetMemory(n * sizeof(TexColorVertex));
                dw = span / stripCount;
                du = 256.0f / stripCount;
                for (j = 0; j < n / 4; j++) {
                    TexColorVertex *q0 = vertex + j * 4, *q1 = vertex + j * 4 + 1, *q2 = vertex + j * 4 + 2,
                                   *q3 = vertex + j * 4 + 3;
                    SetVertexPos(&q0[0], x0 + dw * j, y0, 0.0f);
                    SetVertexUv(&q0[0], du * j, 0.0f);
                    q0[0].color = COL;
                    // Original bug: the middle is only right for y0 == 0.
                    SetVertexPos(&q1[0], x0 + dw * (j + 1), y1 * 0.5f, 0.0f);
                    SetVertexUv(&q1[0], du * (j + 1), 64.0f);
                    q1[0].color = COL;
                    SetVertexPos(&q2[0], x0 + dw * j, y1 * 0.5f, 0.0f);
                    SetVertexUv(&q2[0], du * j, 64.0f);
                    q2[0].color = COL;
                    SetVertexPos(&q3[0], x0 + dw * (j + 1), y1, 0.0f);
                    SetVertexUv(&q3[0], du * (j + 1), 128.0f);
                    q3[0].color = COL;
                }
                sceGuDrawArrayN(GU_SPRITES, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, stripCount, 0, vertex);
            }
        }
    }
    sceGuSetAllStatus(status);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexFunc(GU_MODULATE, GU_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
}

void EffectScreen_DrawKind9(void *arg)
{
    Mat44A proj, view, world;
    Vec3WA at, eye, up;
    Addr status = (Addr)sceGuGetAllStatus();
    int n, ny, r, g, b, a;
    float w, h, sp, wx, zoom, wy, hx, hy, zx, zy, t, u, tv, x, y;
    TexColorVertex *vertex, *q;
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
    Vfpu_Mat4Identity(&view);
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &view);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(GU_MATRIX_WORLD, &world);
    sceGuEnable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_TEXTURE);
    sceGuDepthMask(1);
    EffectScreen_UseShownBuffer();
    w = 512.0f;
    h = w;
    wx = 3.0f;
    zoom = ((Arg *)arg)->zoom;
    Vec3 pos;
    pos.x = ((Arg *)arg)->pos.x;
    pos.y = ((Arg *)arg)->pos.y;
    pos.z = ((Arg *)arg)->pos.z;
    r = ((Arg *)arg)->r;
    g = ((Arg *)arg)->g;
    b = ((Arg *)arg)->b;
    hx = w * 0.5f;
    hy = h * 0.5f;
    wy = h * wx / w;
    a = ((Arg *)arg)->a;
    t = w / wx;
    zy = w * zoom / h;
    int nx = Ceil(t) * 2 + 2;
    ny = Ceil(h / wy);
    vertex = (TexColorVertex *)sceGuGetMemory((nx + ny * 2) * sizeof(TexColorVertex));
    vertex->u = pos.x / w;
    vertex->v = pos.y / h;
    vertex->x = pos.x;
    vertex->y = pos.y;
    vertex->z = 0.0f;
    vertex->color = b << 16 | g << 8 | r;
    n = 1;
    q = vertex + 1;
    for (t = 0.0f; t < w; t += wx) {
        u = t / w - ((Arg *)arg)->amount * zoom * ((t - vertex->x) / hx);
        tv = 1.0f - ((Arg *)arg)->amount * zy * ((h - vertex->y) / hy);
        DrawKind9VTX(q, u, tv, (float)(int)t, (float)(int)h);
    }
    for (t = 0.0f; t < h; t += wy) {
        tv = 1.0f - t / h;
        u = 1.0f - ((Arg *)arg)->amount * zoom * ((w - vertex->x) / hx);
        y = h - t;
        tv -= ((Arg *)arg)->amount * zy * ((y - vertex->y) / hy);
        DrawKind9VTX(q, u, tv, (float)(int)w, (float)(int)y);
    }
    for (t = 0.0f; t < w; t += wx) {
        x = w - t;
        u = 1.0f - t / w - ((Arg *)arg)->amount * zoom * ((x - vertex->x) / hx);
        tv = 0.0f;
        tv += ((Arg *)arg)->amount * zy * vertex->y / hy;
        DrawKind9VTX(q, u, tv, (float)(int)x, 0.0f);
    }
    for (t = 0.0f; t < h; t += wy) {
        u = 0.0f;
        u += ((Arg *)arg)->amount * zoom * pos.x / hx;
        tv = t / h - ((Arg *)arg)->amount * zy * ((t - pos.y) / hy);
        DrawKind9VTX(q, u, tv, 0.0f, (float)(int)t);
    }
    q->u = vertex[1].u;
    q->v = vertex[1].v;
    q->x = vertex[1].x;
    q->y = vertex[1].y;
    q->z = vertex[1].z;
    q->color = vertex[1].color;
    n++;
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_BLEND);
    sceGuEnable(GU_TEXTURE);
    sceGuDrawArray(GU_TRIANGLE_FAN, (void *)GU_VERTEX_TEXTURED, n, 0, vertex);
    sceGuSetAllStatus((void *)status);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexFunc(GU_MODULATE, GU_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
}

typedef struct CopyToWorkVtx {
    short u;
    short v;
    short x;
    short y;
    short z;
} CopyToWorkVtx;

FORCE_INLINE void SetWorkVertex(CopyToWorkVtx *vertex, int u, int v, int x, int y)
{
    vertex->u = u;
    vertex->v = v;
    vertex->x = x;
    vertex->y = y;
    vertex->z = 0;
}

FORCE_INLINE void SetCopyState()
{
    sceGuDisable(GU_CULL_FACE);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuDisable(GU_DITHER);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuDisable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuClear(GU_CLEAR_COLOR);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
}

void EffectScreen_CopyToWork(int color)
{
    void *shownBuffer = EffectScreen_GetShownBuffer();
    Addr state = (Addr)sceGuGetAllStatus();
    void *workBuffer = g_EffectWorkBuffer.buffer;
    if (workBuffer) {
        CopyToWorkVtx *vertex;
        sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)workBuffer, 0x100);
        SetCopyState();
        sceGuTexImage(0, 0x200, 0x200, 0x200, shownBuffer);
        vertex = (CopyToWorkVtx *)sceGuGetMemory(0xA0);
        SetWorkVertex(&vertex[0], 0, 0, 0, 0);
        SetWorkVertex(&vertex[1], 0x3C, 0x110, 0x20, 0x80);
        SetWorkVertex(&vertex[2], 0x3C, 0, 0x20, 0);
        SetWorkVertex(&vertex[3], 0x78, 0x110, 0x40, 0x80);
        SetWorkVertex(&vertex[4], 0x78, 0, 0x40, 0);
        SetWorkVertex(&vertex[5], 0xB4, 0x110, 0x60, 0x80);
        SetWorkVertex(&vertex[6], 0xB4, 0, 0x60, 0);
        SetWorkVertex(&vertex[7], 0xF0, 0x110, 0x80, 0x80);
        SetWorkVertex(&vertex[8], 0xF0, 0, 0x80, 0);
        SetWorkVertex(&vertex[9], 0x12C, 0x110, 0xA0, 0x80);
        SetWorkVertex(&vertex[10], 0x12C, 0, 0xA0, 0);
        // Original typo: 0xC4 should be 0xC0.
        SetWorkVertex(&vertex[11], 0x168, 0x110, 0xC4, 0x80);
        SetWorkVertex(&vertex[12], 0x168, 0, 0xC0, 0);
        SetWorkVertex(&vertex[13], 0x1A4, 0x110, 0xE0, 0x80);
        SetWorkVertex(&vertex[14], 0x1A4, 0, 0xE0, 0);
        SetWorkVertex(&vertex[15], 0x1E0, 0x110, 0x100, 0x80);
        sceGuEnable(GU_TEXTURE);
        sceGuColor(color);
        sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 0x10, 0, vertex);
    }
    sceGuSetAllStatus((void *)state);
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)((g_FrameIndex & 1) ? (void *)VRAM_FRAME1 : (void *)0), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}

void EffectScreen_SetWorkTexture(unsigned int width, unsigned int height)
{
    if (g_EffectWorkBuffer.buffer) {
        sceGuTexFunc(GU_MODULATE, GU_RGB);
        sceGuTexFilter(GU_LINEAR, GU_LINEAR);
        sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
        sceGuTexImage(0, width, height, width, g_EffectWorkBuffer.buffer);
        sceGuScissor(0, 0, 480, 272);
    }
}
