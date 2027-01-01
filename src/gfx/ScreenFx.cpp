#include "game/addr.h"
#include "game/field_screen_funcs.h"
#include "game/frame_globals.h"
#include "game/psp_funcs.h"
#include "game/rect.h"
#include "game/screen_break.h"
#include "game/screen_break_globals.h"
#include "game/screen_buffers.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_fx_globals.h"
#include "game/gu.h"
#include "game/vram.h"

typedef struct TexShortVertex {
    short u, v, x, y, z;
} TexShortVertex;

inline int Min(int a, int b)
{
    return a > b ? b : a;
}

void ScreenFx_DrawToBuffer(void *buffer, int bufferWidth, Addr srcOffset, int size, int x, int y)
{
    int i, width;
    sceGuTexImage(0, size, size, size, (char *)sceGeEdramGetAddr() + srcOffset);
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)buffer, bufferWidth);
    int step = 128;
    width = size * 480 / 512;
    for (i = 0; i < width; i += step) {
        int h = Min(width - i, step);
        TexShortVertex *vertex = (TexShortVertex *)sceGuGetMemory(20);
        int at = h + i;
        vertex[0].u = i;
        vertex[0].v = 0;
        vertex[0].x = bufferWidth * i / size + x;
        vertex[0].y = y;
        vertex[0].z = 0;
        vertex[1].u = at;
        vertex[1].v = size * 272 / 512;
        vertex[1].x = at * bufferWidth / size + x;
        vertex[1].y = bufferWidth * 272 / 512 + y;
        vertex[1].z = 0;
        sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 2, 0, vertex);
    }
}

inline int Conv(int a, int b)
{
    return a * b / 512;
}

void ScreenFx_DrawRect(Addr buffer, int bufferWidth, int srcOffset, int size, Rect *dst, Rect *src)
{
    sceGuTexImage(0, size, size, size, (char *)sceGeEdramGetAddr() + srcOffset);
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)buffer, bufferWidth);
    int step = 128;
    int srcWidth = Conv(src->w - src->x, size);
    int dstWidth = Conv(dst->w - dst->x, bufferWidth);
    int i = Conv(src->x, size);
    int h = Conv(src->w, size);
    for (; i < h; i += step, h = Conv(src->w, size)) {
        h = Min(h - i, step);
        TexShortVertex *vertex = (TexShortVertex *)sceGuGetMemory(20);
        vertex[0].u = i;
        vertex[0].v = Conv(src->y, size);
        vertex[0].x = (i - Conv(src->x, size)) * dstWidth / srcWidth + Conv(dst->x, bufferWidth);
        // Original bug: the rest uses bufferWidth, so this needs both sizes to be equal.
        vertex[0].y = Conv(dst->y, size);
        vertex[0].z = 0;
        int e = h + i;
        vertex[1].u = e;
        vertex[1].v = Conv(src->h, size);
        int x = (e - Conv(src->x, size)) * dstWidth / srcWidth;
        vertex[1].x = x + Conv(dst->x, bufferWidth);
        vertex[1].y = Conv(dst->h, bufferWidth);
        vertex[1].z = 0;
        sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 2, 0, vertex);
    }
}

void ScreenFx_BlurInto(void *dst, int stride, int src, int srcWidth, int offsetX, int offsetY)
{
    sceGuTexImage(0, srcWidth, srcWidth, srcWidth, (char *)sceGeEdramGetAddr() + src);
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)dst, stride);
    sceGuScissor(0, 0, stride * 480 / 512, stride * 272 / 512);
    int step = 8;
    int srcHeight = srcWidth * 272 / 512;
    int x[8], y[8];
    x[0] = offsetX;
    y[0] = offsetX;
    x[1] = -offsetX;
    y[1] = offsetX;
    x[2] = offsetX;
    y[2] = -offsetX;
    x[3] = -offsetX;
    y[3] = -offsetX;
    x[4] = offsetY;
    y[4] = 0;
    x[5] = 0;
    y[5] = offsetY;
    x[6] = -offsetY;
    y[6] = 0;
    x[7] = 0;
    y[7] = -offsetY;
    for (int v = 0; v < srcHeight; v += step) {
        int n = srcHeight - v;
        if (n > step)
            n = step;
        int top = stride * v / srcWidth;
        for (int i = 0; i < 8; i++) {
            int xofs = x[i], yofs = y[i];
            TexShortVertex *vert = (TexShortVertex *)sceGuGetMemory(sizeof(TexShortVertex) * 2);
            vert[0].u = 0;
            vert[0].v = v;
            vert[0].x = xofs;
            vert[0].y = top + yofs;
            vert[0].z = 0;
            vert[1].u = srcWidth * 480 / 512;
            vert[1].v = v + n;
            vert[1].x = stride * 480 / 512 + xofs;
            vert[1].y = (v + n) * stride / srcWidth + yofs;
            vert[1].z = 0;
            sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 2, 0, vert);
        }
    }
    sceGuScissor(0, 0, 480, 272);
}

void ScreenFx_Smooth(Addr addr, int size, int count)
{
    int i, j, rows, h;
    short step;
    void *texPtr = (char *)sceGeEdramGetAddr() + addr;
    sceGuTexImage(0, size, size, size, texPtr);
    unsigned char b = 8;
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)addr, size);
    step = b;
    rows = 272 * size / 512;
    for (i = 0; i < rows; i += step) {
        TexShortVertex *vertex;
        h = rows - i;
        if (step < h)
            h = step;
        vertex = (TexShortVertex *)sceGuGetMemory(sizeof(TexShortVertex) * 2);
        vertex[0].u = 0;
        vertex[0].v = i;
        vertex[0].x = 0;
        vertex[0].y = i;
        vertex[0].z = 0;
        vertex[1].u = 480 * size / 512;
        vertex[1].v = h + i;
        vertex[1].x = 480 * size / 512;
        vertex[1].y = h + i;
        vertex[1].z = 0;
        for (j = 0; j < count; j++)
            sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 2, 0, vertex);
    }
}

ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers)
{
    screenBuffers->work0 = (int)(VRAM_DEPTH);
    screenBuffers->work1 = (int)(0xAA000);
    screenBuffers->work2 = (int)(0xCD000);
    return screenBuffers;
}

struct BeginVtx {
    unsigned short x, y, z;
};

void ScreenFx_Begin(ScreenBuffers *screenBuffers)
{
    int frameParity = (g_FrameIndex & 1) ? 1 : 0;
    struct BeginVtx *vertex;
    screenBuffers->allStatus = sceGuGetAllStatus();
    screenBuffers->shownOffset = frameParity ? 0 : VRAM_FRAME1;
    screenBuffers->frame = (void *)AS_POINTER(frameParity ? VRAM_FRAME1 : 0);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexMode(g_GuPixelFormat, 0, 0, 0);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)AS_POINTER(screenBuffers->work2), 0x100);
    sceGuSetAllStatus((void *)0x40000);
    sceGuLogicalOp(0);
    vertex = (struct BeginVtx *)sceGuGetMemory(sizeof(struct BeginVtx) * 2);
    vertex[0].x = 0;
    vertex[0].y = 0;
    vertex[0].z = 0;
    vertex[1].x = 0x100;
    vertex[1].y = 0x48;
    vertex[1].z = 0;
    sceGuDrawArray(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_POS16), 2, 0, vertex);
    sceGuSetAllStatus(0);
}

void ScreenFx_End(ScreenBuffers *screenBuffers)
{
    sceGuDrawBufferList((void *)AS_POINTER(g_GuPixelFormat), (int *)screenBuffers->frame, 0x200);
    sceGuSetAllStatus(screenBuffers->allStatus);
    sceGuColor(0);
}

void ScreenFx_DrawZoom(ScreenBuffers *screenBuffers, int alpha, float scale)
{
    Rect from;
    Rect to;
    int clampedAlpha;
    float halfWidth;
    float halfHeight;
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuSetStatus(GU_BLEND, 1);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    clampedAlpha = alpha < 0 ? 0 : (alpha > 0xFF ? 0xFF : alpha);
    sceGuColor((clampedAlpha << 24) | 0xFFFFFF);
    halfWidth = scale * 240.0f;
    halfHeight = scale * 136.0f;
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = 240.0f - halfWidth;
    to.y = 136.0f - halfHeight;
    to.w = halfWidth + 240.0f;
    to.h = halfHeight + 136.0f;
    ScreenFx_DrawRect((Addr)screenBuffers->frame, 0x200, screenBuffers->shownOffset, 0x200, &to, &from);
    sceGuSetStatus(GU_TEXTURE, 0);
    sceGuSetStatus(GU_BLEND, 0);
}

void ScreenFx_DrawBloom(ScreenBuffers *screenBuffers, unsigned int threshold, unsigned int passes, int intensity)
{
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuColor(threshold << 0x10 | threshold << 8 | threshold);
    ScreenFx_DrawToBuffer((void *)AS_POINTER(screenBuffers->work0), 0x100, (Addr)screenBuffers->frame, 0x200, 0, 0);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer((void *)AS_POINTER(screenBuffers->work1), 0x80, screenBuffers->work0, 0x100, 0, 0);
    sceGuSetStatus(GU_BLEND, 1);
    sceGuBlendFunc(GU_ADD, GU_OTHER_COLOR, GU_FIXED, 0, 0);
    ScreenFx_Smooth(screenBuffers->work1, 0x80, passes);
    sceGuSetStatus(GU_BLEND, 0);
    sceGuColor(intensity << 0x18 | 0xffffff);
    ScreenFx_DrawToBuffer((void *)AS_POINTER(screenBuffers->work2), 0x80, screenBuffers->work1, 0x80, 0, 0);
    sceGuSetStatus(GU_BLEND, 1);
    sceGuSetStatus(GU_SCISSOR_TEST, 1);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, 0xffffffff);
    ScreenFx_BlurInto((void *)AS_POINTER(screenBuffers->work2), 0x80, screenBuffers->work1, 0x80, 1, 2);
    sceGuSetStatus(GU_SCISSOR_TEST, 0);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, 0xffffffff);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(screenBuffers->frame, 0x200, screenBuffers->work2, 0x80, 0, 0);
    sceGuSetStatus(GU_BLEND, 0);
    sceGuSetStatus(GU_TEXTURE, 0);
}

void ScreenFx_DrawShifted(ScreenBuffers *screenBuffers, int dx, int dy)
{
    Rect from;
    Rect to;
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuColor(-1);
    ScreenFx_DrawToBuffer((void *)AS_POINTER(screenBuffers->work0), 0x100, (Addr)screenBuffers->frame, 0x200, 0, 0);
    sceGuColor(0x80FFFFFF);
    sceGuSetStatus(GU_BLEND, 1);
    from.x = 0;
    from.y = 0;
    from.w = 0x1E0;
    from.h = 0x110;
    to.x = dx;
    to.y = dy;
    to.w = dx + 0x1E0;
    to.h = dy + 0x110;
    ScreenFx_DrawRect((Addr)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = -dx;
    to.y = -dy;
    to.w = 0x1E0 - dx;
    to.h = 0x110 - dy;
    ScreenFx_DrawRect((Addr)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuColor(0x40FFFFFF);
    to.x = dx * 2;
    to.y = dy * 2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((Addr)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    to.x = dx * -2;
    to.y = dy * -2;
    to.w = to.x + 0x1E0;
    to.h = to.y + 0x110;
    ScreenFx_DrawRect((Addr)screenBuffers->frame, 0x200, screenBuffers->work0, 0x100, &to, &from);
    sceGuSetStatus(GU_TEXTURE, 0);
    sceGuSetStatus(GU_BLEND, 0);
}

void ScreenFx_Stop(void)
{
    g_ScreenBreak.flags = 0;
    g_ScreenBreak.flags |= SCREEN_BREAK_DONE;
}

void ScreenFx_Reset(void)
{
    FieldScreen_ResetState();
}

void ScreenFx_SaveOrRestore(int mode)
{
    FieldScreen_SaveOrRestore((mode & 0xFF));
}

void ScreenFx_DrawWave(void)
{
    FieldScreen_DrawWave();
}

Addr ScreenFx_GetBarModePtr(void)
{
    return (Addr)FieldScreen_GetBarModePtr();
}

Addr ScreenFx_GetScriptVar14Ptr(void)
{
    return (Addr)FieldScreen_GetScriptVar14Ptr();
}

Addr ScreenFx_GetScriptVar15Ptr(void)
{
    return (Addr)FieldScreen_GetScriptVar15Ptr();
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

void ScreenFx_SetFilterOn(bool enabled)
{
    FieldScreen_SetFilterOn(enabled);
}
