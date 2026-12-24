#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) V { float x, y, z; unsigned int w; } V;
typedef struct Vtx { float u, v; int color; float x, y, z; } Vtx;
typedef struct Zoom { int count; int alphaStart, alphaEnd; int red, green, blue; int alpha; float startScaleX, startScaleY; float texScale; float scaleX, scaleY, offsetX, offsetY; } Zoom;
int func_08996A84(void);
void Vfpu_Mat4Identity(Mat44A *);
void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
void sceGuSetMatrix(int, Mat44A *);
void func_089994E4(Mat44A *, V *, V *, V *);
void sceGuEnable(int);
void func_0899699C(int);
void sceGuTexScale(float, float);
void sceGuTexOffset(float, float);
void sceGuTexFunc(int, unsigned int);
void sceGuTexFilter(int, int);
void func_08997110(int, int, int, int);
void sceGuScissor(int, int, int, int);
void sceGuDepthMask(int);
void EffectScreen_SetWorkTexture(int, int);
float func_08988D40(float);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
void sceGuDrawArrayN(int, int, int, int, const void *, const void *);
void sceGuSetAllStatus(int);
static inline void Set(V *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; v->w = 0; }
static inline void Pos(Vtx *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
static inline void Uv(Vtx *v, float a, float b) { v->u = a; v->v = b; }
#define COL ((alpha << 24 | b << 16) | (g << 8 | r))
void EffectScreen_DrawZoomBlur(Zoom *s) {
    Mat44A proj, view, world;
    V at, eye, up;
    int st = func_08996A84();
    int i, j, n, cnt, step;
    float sx, sy, dx, dy;
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &proj);
    Vfpu_Mat4Identity(&view);
    func_089994E4(&view, &eye, &at, &up);
    sceGuSetMatrix(1, &view);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(2, &world);
    sceGuEnable(4);
    func_0899699C(1);
    sceGuTexScale(s->texScale, s->texScale);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexFunc(0, 0);
    sceGuTexFilter(1, 1);
    func_08997110(1, 0, 0, 0);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(9);
    sceGuDepthMask(1);
    EffectScreen_SetWorkTexture(0x100, 0x80);
    if (s->startScaleX > 1.0f) {
        s->startScaleX = 1.0f;
    } else if (s->startScaleX < 0.0f) {
        s->startScaleX = 0.0f;
    }
    if (s->startScaleY > 1.0f) {
        s->startScaleY = 1.0f;
    } else if (s->startScaleY < 0.0f) {
        s->startScaleY = 0.0f;
    }
    int a0 = s->alphaStart, a1 = s->alphaEnd, r = s->red, g = s->green, b = s->blue;
    int a = s->alpha;
    a0 = (int)(a0 * ((float)a / 255.0f));
    a1 = (int)(a1 * ((float)a / 255.0f));
    step = 0;
    dx = 0.0f;
    dy = dx;
    n = s->count - 1;
    if (n > 0) {
        step = (a1 - a0) / n;
        dx = (1.0f - s->startScaleX) / n;
        dy = (1.0f - s->startScaleY) / n;
    }
    sx = s->startScaleX;
    sy = s->startScaleY;
    for (i = 0; i < s->count; i++) {
        int alpha = a + i * step;
        float zx = sx + i * dx, zy = sy + i * dy;
        float w = 480.0f, h = 272.0f;
        w *= zx;
        h *= zy;
        float x0 = w * -0.5f, y0 = h * -0.5f, x1 = w * 0.5f, y1 = h * 0.5f;
        x0 = x0 * s->scaleX;
        y0 = y0 * s->scaleY;
        x1 = x1 * s->scaleX;
        y1 = y1 * s->scaleY;
        x0 += 240.0f;
        y0 += 136.0f;
        x1 += 240.0f;
        y1 += 136.0f;
        x0 += s->offsetX;
        y0 += s->offsetY;
        x1 += s->offsetX;
        y1 += s->offsetY;
        float c = x1 - x0;
        Vtx *v;
        cnt = func_08988D40(c * 0.015625f);
        n = cnt * 4;
        if (n >= 4) {
            if (n == 4) {
                v = (Vtx *)sceGuGetMemory(0x30);
                Pos(&v[0], x0, y0, 0.0f);
                Uv(&v[0], 0.0f, 0.0f);
                v[0].color = COL;
                Vtx *second = v + 1;
                Pos(second, x1, y1, 0.0f);
                Uv(second, 256.0f, 128.0f);
                second->color = COL;
                sceGuDrawArray(6, 0x80019F, 2, 0, v);
            } else {
                float du, dw;
                v = (Vtx *)sceGuGetMemory(n * sizeof(Vtx));
                dw = c / cnt;
                du = 256.0f / cnt;
                for (j = 0; j < n / 4; j++) {
                    Vtx *q0 = v + j * 4, *q1 = v + j * 4 + 1, *q2 = v + j * 4 + 2, *q3 = v + j * 4 + 3;
                    Pos(&q0[0], x0 + dw * j, y0, 0.0f);
                    Uv(&q0[0], du * j, 0.0f);
                    q0[0].color = COL;
                    Pos(&q1[0], x0 + dw * (j + 1), y1 * 0.5f, 0.0f);
                    Uv(&q1[0], du * (j + 1), 64.0f);
                    q1[0].color = COL;
                    Pos(&q2[0], x0 + dw * j, y1 * 0.5f, 0.0f);
                    Uv(&q2[0], du * j, 64.0f);
                    q2[0].color = COL;
                    Pos(&q3[0], x0 + dw * (j + 1), y1, 0.0f);
                    Uv(&q3[0], du * (j + 1), 128.0f);
                    q3[0].color = COL;
                }
                sceGuDrawArrayN(6, 0x80019F, 4, cnt, 0, v);
            }
        }
    }
    sceGuSetAllStatus(st);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexFunc(0, 1);
    sceGuTexFilter(0, 0);
}
#ifdef __cplusplus
}
#endif
