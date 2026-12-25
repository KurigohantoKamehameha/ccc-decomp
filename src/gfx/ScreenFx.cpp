#include "game/field_screen_funcs.h"
#include "game/frame_globals.h"
#include "game/psp_funcs.h"
#include "game/rect.h"
#include "game/screen_break.h"
#include "game/screen_break_globals.h"
#include "game/screen_buffers.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_fx_globals.h"

extern "C" {
char *sceGeEdramGetAddr(void);
extern int FieldScreen_IsFadeDone();
extern int FieldScreen_IsFieldFadeDone();
}

struct Vtx {
    short u, v, x, y, z;
};

inline int Min(int a, int b)
{
    return a > b ? b : a;
}

void ScreenFx_DrawToBuffer(void *buf, int bw, int off, int size, int x, int y)
{
    int i, n;
    sceGuTexImage(0, size, size, size, sceGeEdramGetAddr() + off);
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)buf, bw);
    int step = 128;
    n = size * 480 / 512;
    for (i = 0; i < n; i += step) {
        int h = Min(n - i, step);
        Vtx *v = (Vtx *)sceGuGetMemory(20);
        int at = h + i;
        v[0].u = i;
        v[0].v = 0;
        v[0].x = bw * i / size + x;
        v[0].y = y;
        v[0].z = 0;
        v[1].u = at;
        v[1].v = size * 272 / 512;
        v[1].x = at * bw / size + x;
        v[1].y = bw * 272 / 512 + y;
        v[1].z = 0;
        sceGuDrawArray(6, (void *)0x800102, 2, 0, v);
    }
}

struct Rc {
    int x0, y0, x1, y1;
};

inline int Conv(int a, int b)
{
    return a * b / 512;
}

void ScreenFx_DrawRect(int buf, int bw, int off, int size, Rect *dst, Rect *src)
{
    sceGuTexImage(0, size, size, size, sceGeEdramGetAddr() + off);
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)buf, bw);
    int step = 128;
    int sw = Conv(((Rc *)src)->x1 - ((Rc *)src)->x0, size);
    int dw = Conv(((Rc *)dst)->x1 - ((Rc *)dst)->x0, bw);
    int i = Conv(((Rc *)src)->x0, size);
    int h = Conv(((Rc *)src)->x1, size);
    for (; i < h; i += step, h = Conv(((Rc *)src)->x1, size)) {
        h = Min(h - i, step);
        Vtx *v = (Vtx *)sceGuGetMemory(20);
        v[0].u = i;
        v[0].v = Conv(((Rc *)src)->y0, size);
        v[0].x = (i - Conv(((Rc *)src)->x0, size)) * dw / sw + Conv(((Rc *)dst)->x0, bw);
        v[0].y = Conv(((Rc *)dst)->y0, size);
        v[0].z = 0;
        int e = h + i;
        v[1].u = e;
        v[1].v = Conv(((Rc *)src)->y1, size);
        int x = (e - Conv(((Rc *)src)->x0, size)) * dw / sw;
        v[1].x = x + Conv(((Rc *)dst)->x0, bw);
        v[1].y = Conv(((Rc *)dst)->y1, bw);
        v[1].z = 0;
        sceGuDrawArray(6, (void *)0x800102, 2, 0, v);
    }
}

struct Vert {
    unsigned short u, v;
    short x, y, z;
};

void ScreenFx_BlurInto(void *dst, int stride, int src, int sw, int ox, int oy)
{
    sceGuTexImage(0, sw, sw, sw, (char *)sceGeEdramGetAddr() + src);
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)dst, stride);
    sceGuScissor(0, 0, stride * 480 / 512, stride * 272 / 512);
    int step = 8;
    int sh = sw * 272 / 512;
    int x[8], y[8];
    x[0] = ox;
    y[0] = ox;
    x[1] = -ox;
    y[1] = ox;
    x[2] = ox;
    y[2] = -ox;
    x[3] = -ox;
    y[3] = -ox;
    x[4] = oy;
    y[4] = 0;
    x[5] = 0;
    y[5] = oy;
    x[6] = -oy;
    y[6] = 0;
    x[7] = 0;
    y[7] = -oy;
    for (int v = 0; v < sh; v += step) {
        int n = sh - v;
        if (n > step)
            n = step;
        int top = stride * v / sw;
        for (int i = 0; i < 8; i++) {
            int xofs = x[i], yofs = y[i];
            Vert *p = (Vert *)sceGuGetMemory(sizeof(Vert) * 2);
            p[0].u = 0;
            p[0].v = v;
            p[0].x = xofs;
            p[0].y = top + yofs;
            p[0].z = 0;
            p[1].u = sw * 480 / 512;
            p[1].v = v + n;
            p[1].x = stride * 480 / 512 + xofs;
            p[1].y = (v + n) * stride / sw + yofs;
            p[1].z = 0;
            sceGuDrawArray(6, (void *)0x800102, 2, 0, p);
        }
    }
    sceGuScissor(0, 0, 480, 272);
}

typedef struct SmoothVtx {
    short u, v;
    short x, y, z;
} SmoothVtx;

void ScreenFx_Smooth(int addr, int size, int count)
{
    int i, j, rows, h;
    short step;
    void *p = sceGeEdramGetAddr() + addr;
    sceGuTexImage(0, size, size, size, p);
    unsigned char b = 8;
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)addr, size);
    step = b;
    rows = 272 * size / 512;
    for (i = 0; i < rows; i += step) {
        SmoothVtx *v;
        h = rows - i;
        if (step < h)
            h = step;
        v = (SmoothVtx *)sceGuGetMemory(sizeof(SmoothVtx) * 2);
        v[0].u = 0;
        v[0].v = i;
        v[0].x = 0;
        v[0].y = i;
        v[0].z = 0;
        v[1].u = 480 * size / 512;
        v[1].v = h + i;
        v[1].x = 480 * size / 512;
        v[1].y = h + i;
        v[1].z = 0;
        for (j = 0; j < count; j++)
            sceGuDrawArray(6, (void *)0x800102, 2, 0, v);
    }
}

ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers)
{
    screenBuffers->work0 = (int)(0x88000);
    screenBuffers->work1 = (int)(0xAA000);
    screenBuffers->work2 = (int)(0xCD000);
    return screenBuffers;
}

struct BeginVtx {
    unsigned short x, y, z;
};

void ScreenFx_Begin(ScreenBuffers *screenBuffers)
{
    int f = (g_FrameIndex & 1) ? 1 : 0;
    struct BeginVtx *v;
    screenBuffers->allStatus = sceGuGetAllStatus();
    screenBuffers->shownOffset = f ? 0 : 0x44000;
    screenBuffers->frame = (void *)(f ? 0x44000 : 0);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuTexMode(g_GuPixelFormat, 0, 0, 0);
    sceGuTexWrap(1, 1);
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)screenBuffers->work2, 0x100);
    sceGuSetAllStatus((void *)0x40000);
    sceGuLogicalOp(0);
    v = (struct BeginVtx *)sceGuGetMemory(sizeof(struct BeginVtx) * 2);
    v[0].x = 0;
    v[0].y = 0;
    v[0].z = 0;
    v[1].x = 0x100;
    v[1].y = 0x48;
    v[1].z = 0;
    sceGuDrawArray(6, (void *)0x800100, 2, 0, v);
    sceGuSetAllStatus(0);
}

void ScreenFx_End(ScreenBuffers *screenBuffers)
{
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)screenBuffers->frame, 0x200);
    sceGuSetAllStatus(screenBuffers->allStatus);
    sceGuColor(0);
}

void ScreenFx_DrawZoom(ScreenBuffers *screenBuffers, int alpha, float scale)
{
    Rect from;
    Rect to;
    int a;
    float hw;
    float hh;
    sceGuSetStatus(9, 1);
    sceGuSetStatus(4, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    a = alpha < 0 ? 0 : (alpha > 0xFF ? 0xFF : alpha);
    sceGuColor((a << 24) | 0xFFFFFF);
    hw = scale * 240.0f;
    hh = scale * 136.0f;
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = 240.0f - hw;
    to.y = 136.0f - hh;
    to.w = hw + 240.0f;
    to.h = hh + 136.0f;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->shownOffset, 0x200, &to, &from);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(4, 0);
}

void ScreenFx_DrawBloom(ScreenBuffers *screenBuffers, unsigned int param_2, unsigned int param_3, int param_4)
{
    int param_1 = (int)screenBuffers;
    sceGuSetStatus(9, 1);
    sceGuColor(param_2 << 0x10 | param_2 << 8 | param_2);
    ScreenFx_DrawToBuffer((void *)(*(unsigned int *)(param_1 + 8)), 0x100, *(unsigned int *)(param_1 + 4), 0x200, 0, 0);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(
        (void *)(*(unsigned int *)(param_1 + 0xc)), 0x80, *(unsigned int *)(param_1 + 8), 0x100, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuBlendFunc(0, 0, 10, 0, 0);
    ScreenFx_Smooth(*(unsigned int *)(param_1 + 0xc), 0x80, param_3);
    sceGuSetStatus(4, 0);
    sceGuColor(param_4 << 0x18 | 0xffffff);
    ScreenFx_DrawToBuffer(
        (void *)(*(unsigned int *)(param_1 + 0x10)), 0x80, *(unsigned int *)(param_1 + 0xc), 0x80, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuSetStatus(2, 1);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    ScreenFx_BlurInto((void *)(*(unsigned int *)(param_1 + 0x10)), 0x80, *(unsigned int *)(param_1 + 0xc), 0x80, 1, 2);
    sceGuSetStatus(2, 0);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(
        (void *)(*(unsigned int *)(param_1 + 4)), 0x200, *(unsigned int *)(param_1 + 0x10), 0x80, 0, 0);
    sceGuSetStatus(4, 0);
    sceGuSetStatus(9, 0);
    return;
}

void ScreenFx_DrawShifted(ScreenBuffers *screenBuffers, int dx, int dy)
{
    Rect from;
    Rect to;
    sceGuSetStatus(9, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuColor(-1);
    ScreenFx_DrawToBuffer((void *)screenBuffers->work0, 0x100, (int)screenBuffers->frame, 0x200, 0, 0);
    sceGuColor(0x80FFFFFF);
    sceGuSetStatus(4, 1);
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = dx;
    to.y = dy;
    to.w = dx + 0x1E0;
    to.h = dy + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = -dx;
    to.y = -dy;
    to.w = 0x1E0 - dx;
    to.h = 0x110 - dy;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuColor(0x40FFFFFF);
    to.x = dx * 2;
    to.y = dy * 2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = dx * -2;
    to.y = dy * -2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((int)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(4, 0);
}

void ScreenFx_Stop(void)
{
    g_ScreenBreak.flags = 0;
    g_ScreenBreak.flags |= 0x10;
}

void ScreenFx_Reset(void)
{
    FieldScreen_ResetState();
}

void ScreenFx_SaveOrRestore(int p0)
{
    FieldScreen_SaveOrRestore((p0 & 0xFF));
}

void ScreenFx_DrawWave(void)
{
    FieldScreen_DrawWave();
}

int ScreenFx_GetBarModePtr(void)
{
    return (int)FieldScreen_GetBarModePtr();
}

int ScreenFx_GetScriptVar14Ptr(void)
{
    return (int)FieldScreen_GetScriptVar14Ptr();
}

int ScreenFx_GetScriptVar15Ptr(void)
{
    return (int)FieldScreen_GetScriptVar15Ptr();
}

void ScreenFx_StartFade(int a, int b, int c, int d)
{
    FieldScreen_StartFade(a, b, c, d);
}

int ScreenFx_IsFadeDone(void)
{
    return FieldScreen_IsFadeDone();
}

void ScreenFx_StartFieldFade(int a, int b, int c)
{
    FieldScreen_StartFieldFade(a, b, c);
}

int ScreenFx_IsFieldFadeDone(void)
{
    return FieldScreen_IsFieldFadeDone();
}

void ScreenFx_SetFilterOn(int p0)
{
    FieldScreen_SetFilterOn((p0 & 0xFF));
}
