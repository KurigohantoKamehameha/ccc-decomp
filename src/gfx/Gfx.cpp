#include "game/color.h"
#include "game/edram_funcs.h"
#include "game/frame_globals.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"
#include "game/gfx_cmds.h"
#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/gfx_light.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/palette.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int g_VblankCount;
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelDelayThreadCB(unsigned int);
extern int sceDisplayWaitVblankStartCB(void);
extern void func_0899E8F4(int, void (*)(void), int);
extern void scePowerSetClockFrequency630(int, int, int);
extern int D_08A2973C;
extern int D_08A29740;
extern int D_08A29744;
extern float g_ScreenWidth;
extern float D_08A2972C;
extern float g_ScreenAspect;
extern int D_08A29810[1];
void *func_089966EC(int, int);
}

struct Rc {
    int x, y, w, h;
};

void Gfx_PushScissorRect(int layer, int pri, float dx, float dy, float h, float w)
{
    struct Rc r;
    r.x = 0;
    r.y = 0;
    r.w = (int)w;
    r.h = (int)h;
    GfxCmd_PushScissor((Rect *)&r, layer, pri, dx, dy);
}

void Gfx_PushScreenScissor(void *a, void *b)
{
    Gfx_PushScissorRect((int)a, (int)b, 0.0f, 0.0f, 480.0f, 272.0f);
}

void Gfx_OnVblank(void)
{
    g_VblankCount++;
    g_FrameVblanks++;
}

void Gfx_WaitVblank(int n)
{
    sceKernelDelayThread(1);
    while (g_FrameVblanks < n - 1)
        sceKernelDelayThreadCB(1);
    sceDisplayWaitVblankStartCB();
    Gfx_CountLostFrames();
}

void Gfx_CountLostFrames(void)
{
    int t = 0;
    if (g_FrameVblanks - 2)
        t = g_FrameVblanks + g_LostFrames - 2;
    g_LostFrames = t;
    g_FrameVblanks = 0;
}

int Gfx_GetLostFrames(void)
{
    return g_LostFrames;
}

void Gfx_ClearLostFrames(void)
{
    g_LostFrames = 0;
}

void Gfx_SwapBuffers(void)
{
    sceGuSwapBuffers();
    g_FrameIndex++;
}

void Gfx_Init(void)
{
    GfxLight l;
    RenderQueue_Init();
    Gfx_InitMatrixStack();
    sceGuInit();
    sceGuStart(0, g_GuDisplayList, 0x80000);
    sceGuDrawBuffer(1, 0, 0x200);
    sceGuDispBuffer(0x1E0, 0x110, (void *)0x44000, 0x200);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuOffset(0x710, 0x778);
    sceGuViewport(0x800, 0x800, 0x1E0, 0x110);
    sceGuDepthRange(0xC350, 0x2710);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(2);
    sceGuDepthFunc(7);
    sceGuEnable(1);
    Gfx_ResetState();
    l.index = 0;
    l.components = 2;
    l.type = 0;
    l.color = -1;
    l.x = 1.0f;
    l.y = -1.0f;
    l.z = 0.0f;
    Gfx_SetLight(&l);
    l.index = 1;
    Gfx_SetLight(&l);
    l.index = 2;
    Gfx_SetLight(&l);
    l.index = 3;
    Gfx_SetLight(&l);
    Gfx_EnableLight(0xB, 0);
    Gfx_EnableLight(0xC, 0);
    Gfx_EnableLight(0xD, 0);
    Gfx_EnableLight(0xE, 0);
    sceGuEnable(0xA);
    sceGuFog(14.5f, 25.0f, 0xFFFFFF);
    sceGuAmbient((int *)0xFF9B9B9B);
    sceGuAmbientColor(0x808080);
    Vfpu_Mat4Identity(g_ViewMatrix);
    Gfx_SetViewMatrix((const float *)g_ViewMatrix);
    Gfx_SetPerspective(0.7853982f, 480.0f, 272.0f, D_08A29734, g_FarPlane);
    sceGuClearColor(0);
    sceGuClearDepth(0);
    sceGuClearStencil(0);
    Gfx_SetClearValues(0, 0, 0);
    func_0899E8F4(0, Gfx_OnVblank, 0);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(1);
    Edram_Init();
    scePowerSetClockFrequency630(333, 333, 166);
}

void Gfx_SetLight(GfxLight *gfxLight)
{
    sceGuLightColor(gfxLight->index, 1, gfxLight->color);
    sceGuLightColor(gfxLight->index, 2, gfxLight->color);
    sceGuLightColor(gfxLight->index, 4, gfxLight->color);
    sceGuLight(gfxLight->index, gfxLight->type, gfxLight->components, ((int *)&gfxLight->x));
}

void Gfx_EnableLight(unsigned char n, unsigned char on)
{
    int s = 0xB;
    if (n == 1)
        s = 0xC;
    else if (n == 2)
        s = 0xD;
    else if (n == 3)
        s = 0xE;
    if (on)
        sceGuEnable(s);
    else
        sceGuDisable(s);
}

void Gfx_StartList(void)
{
    sceGuStart(0, g_GuDisplayList, 0x80000);
}

void Gfx_FinishList(void)
{
    sceGuFinish();
    sceGuSync(0, 0);
}

void Gfx_SetClearValues(int a, int b, int c)
{
    sceGuClearColor(a);
    D_08A2973C = a;
    sceGuClearDepth(b);
    D_08A29740 = b;
    sceGuClearStencil(c);
    D_08A29744 = c;
}

void Gfx_SetWorldMatrix(const void *m)
{
    sceGuSetMatrix(2, (const float *)m);
}

void Gfx_SetProjectionMatrix(const float *m)
{
    sceVfpuMemcpy((unsigned int *)g_ProjectionMatrix, (const unsigned int *)m, 0x40);
    sceGuSetMatrix(0, m);
}

void Gfx_SetViewMatrix(const float *m)
{
    sceVfpuMemcpy((unsigned int *)g_ViewMatrix, (const unsigned int *)m, 0x40);
    sceGuSetMatrix(1, m);
}

void Gfx_InitMatrixStack(void)
{
    g_MatrixStackTop = g_MatrixStack;
    Vfpu_Mat4Identity(g_MatrixStack);
}

void Gfx_PopMatrix(void)
{
    if (g_MatrixStackTop > g_MatrixStack) {
        g_MatrixStackTop--;
        Gfx_SetWorldMatrix(g_MatrixStackTop);
    } else {
        Mat4 m;
        Vfpu_Mat4Identity(&m);
        Gfx_SetWorldMatrix(&m);
    }
}

void Gfx_PushMatrix(Mat4 *m)
{
    if (g_MatrixStackTop < g_MatrixStack + 32) {
        g_MatrixStackTop++;
        sceVfpuMemcpy((unsigned int *)g_MatrixStackTop, (const unsigned int *)m, 0x40);
        Gfx_SetWorldMatrix(m);
    } else {
        Gfx_SetWorldMatrix(m);
    }
}

void Gfx_SetPerspective(float fov, float width, float height, float znear, float zfar)
{
    float c, s, cot, asp, d, sum;
    g_ScreenWidth = width;
    D_08A2972C = height;
    g_ScreenAspect = width / height;
    D_08A29734 = znear;
    g_FarPlane = zfar;
    c = cosf(fov * 0.5f);
    s = sinf(fov * 0.5f);
    cot = c / s;
    asp = 1.0f / g_ScreenAspect;
    d = 1.0f / (znear - zfar);
    sum = znear + zfar;
    g_ProjectionMatrix[0] = asp * cot;
    g_ProjectionMatrix[1] = 0.0f;
    g_ProjectionMatrix[2] = 0.0f;
    g_ProjectionMatrix[3] = 0.0f;
    g_ProjectionMatrix[4] = 0.0f;
    g_ProjectionMatrix[5] = cot;
    g_ProjectionMatrix[6] = 0.0f;
    g_ProjectionMatrix[7] = 0.0f;
    g_ProjectionMatrix[8] = 0.0f;
    g_ProjectionMatrix[9] = 0.0f;
    g_ProjectionMatrix[10] = d * sum;
    g_ProjectionMatrix[11] = -1.0f;
    g_ProjectionMatrix[12] = 0.0f;
    g_ProjectionMatrix[13] = 0.0f;
    g_ProjectionMatrix[14] = 2.0f * znear * zfar * d;
    g_ProjectionMatrix[15] = 0.0f;
    Gfx_SetProjectionMatrix(g_ProjectionMatrix);
}

void Gfx_FlushDisplayLists(void)
{
    int *a = (int *)g_MainDrawBuffer;
    int *b;
    RenderQueue_Run(a);
    b = (int *)g_OverlayDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = (char *)a;
    a[0] = 0;
    g_OverlayDrawQueue = (char *)b;
    b[0] = 0;
}

void Gfx_RotatePoint(float *x, float *y, float t)
{
    float c = Vfpu_Cosf(t);
    float s = Vfpu_Sinf(t);
    float nx = *x * c - *y * s;
    float ny = *x * s + *y * c;
    *x = nx;
    *y = ny;
}

void Gfx_SetRecolorMode2(void)
{
    g_RecolorMode = 2;
}

void Gfx_SetRecolorMode3(void)
{
    g_RecolorMode = 3;
}

void *Gfx_UseTexture(unsigned int id)
{
    void *p;
    if (id == g_CurrentTextureId)
        return (void *)g_CurrentTexture;
    p = TexBank_GetImage(id);
    if (!p)
        return 0;
    TexRef_BindImage((TexRef *)p, id);
    g_CurrentTexture = (int)p;
    g_CurrentTextureId = id;
    return p;
}

int Gfx_DrawPoly(TexColorVertex *src, int a, int b, int c, int layer, int pri, float dx, float dy)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, pri);
        cmd->type = 2;
        cmd->vertices = sceGuGetMemory(0x60);
        memcpy(cmd->vertices, src, 0x60);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = a;
        cmd->flip = b;
        cmd->texture = c;
        Gfx_FlipQuad(cmd->vertices, b);
        return 1;
    }
    return 0;
}

int Gfx_DrawCircle(int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 5;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->segments = a;
    cmd->texture = d;
    cmd->blend = c;
    cmd->edgeColor = b;
    cmd->centerColor = b;
    return 1;
}

int Gfx_DrawCircleGradient(
    int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 5;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->segments = a;
    cmd->texture = e;
    cmd->blend = d;
    cmd->centerColor = b;
    cmd->edgeColor = c;
    return 1;
}

int Gfx_DrawRing(
    int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2, float y2)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 6;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->radius2 = y2;
    cmd->segments = a;
    cmd->texture = d;
    cmd->blend = c;
    cmd->color2 = b;
    cmd->color = b;
    return 0;
}

int Gfx_DrawRingGradient(
    int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2, float y2)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 6;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->radius = x2;
    cmd->radius2 = y2;
    cmd->segments = a;
    cmd->texture = e;
    cmd->blend = d;
    cmd->color = b;
    cmd->color2 = c;
    return 0;
}

int Gfx_DrawTriangle(
    TexColorVertex *src, int a, TexColorVertex *texColorVertex, int c, int layer, int pri, float dx, float dy)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, pri);
        cmd->type = 0xA;
        cmd->vertices = sceGuGetMemory(0x48);
        memcpy(cmd->vertices, src, 0x48);
        for (i = 0; i < 3; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = a;
        cmd->flip = (int)texColorVertex;
        cmd->texture = c;
        Gfx_FlipQuad(cmd->vertices, (int)texColorVertex);
        return 1;
    }
    return 0;
}

struct TexInfo {
    char pad0[0x14];
    unsigned int flags;
};

struct TexSet {
    char pad0[8];
    TexInfo *info;
};

int Gfx_DrawSprite(
    int color, int a, int b, int tex, int layer, int pri, float x, float y, float sx, float sy, float rot)
{
    TexRef *texture = TexBank_GetImage(tex);
    GfxQuadCmd *cmd;
    if (texture == 0 || (((TexSet *)texture->texture)->info->flags & 1) == 0)
        return 0;
    cmd = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (cmd) {
        float hw;
        float hh;
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, pri);
        cmd->type = 0xB;
        hw = (float)texture->halfWidth * sx;
        hh = (float)texture->halfHeight * sy;
        cmd->vertices[0].x = -hw;
        cmd->vertices[0].y = -hh;
        cmd->vertices[1].x = hw;
        cmd->vertices[1].y = -hh;
        cmd->vertices[2].x = -hw;
        cmd->vertices[2].y = hh;
        cmd->vertices[3].x = hw;
        cmd->vertices[3].y = hh;
        for (i = 0; i < 4; i++)
            Gfx_RotatePoint(&cmd->vertices[i].x, &cmd->vertices[i].y, rot);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].color = color;
            cmd->vertices[i].x += x;
            cmd->vertices[i].y += y;
        }
        cmd->offsetX = 0.0f;
        cmd->offsetY = 0.0f;
        cmd->flip = b;
        cmd->blend = a;
        cmd->texture = tex;
        Gfx_FlipQuad(cmd->vertices, cmd->flip);
        return 1;
    }
    return 0;
}

struct C {
    char p[0x14];
    unsigned int flags;
};

struct B {
    char p[8];
    struct C *image;
};

int Gfx_DrawTiledImage(float x, float y, TexColorVertex *src, int a, int b, int id, int c, int d)
{
    struct TexRef *texture = TexBank_GetImage(id);
    struct GfxQuadCmd *cmd;
    if (!texture || !(((struct B *)texture->texture)->image->flags & 1))
        return 0;
    cmd = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, c, d);
    cmd->type = 0xB;
    memcpy(&cmd->vertices, src, 0x60);
    cmd->offsetX = x;
    cmd->offsetY = y;
    cmd->blend = a;
    cmd->flip = b;
    cmd->texture = id;
    Gfx_FlipQuad((TexColorVertex *)&cmd->vertices, cmd->flip);
    return 1;
}

#define SWAP(a, b)                                                                                                     \
    {                                                                                                                  \
        float tu = (a).u, tv = (a).v;                                                                                  \
        (a).u = (b).u;                                                                                                 \
        (a).v = (b).v;                                                                                                 \
        (b).u = tu;                                                                                                    \
        (b).v = tv;                                                                                                    \
    }

void Gfx_FlipQuad(TexColorVertex *texColorVertex, int mode)
{
    switch (mode) {
    case 1:
        SWAP(texColorVertex[0], texColorVertex[1]);
        SWAP(texColorVertex[2], texColorVertex[3]);
        break;
    case 2:
        SWAP(texColorVertex[0], texColorVertex[2]);
        SWAP(texColorVertex[1], texColorVertex[3]);
        break;
    case 3:
        SWAP(texColorVertex[0], texColorVertex[3]);
        SWAP(texColorVertex[1], texColorVertex[2]);
        break;
    }
}

typedef struct Tex {
    int pad0[3];
    Palette *clut;
} Tex;

#define LUM(r, g, b) ((r) * 0.299f + (g) * 0.587f + (b) * 0.114f)
#define MIX(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255)
#define MIXF(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255.0f)
#define P5551(r, g, b, a) ((a) << 15 | ((b) >> 3) << 10 | ((g) >> 3) << 5 | (r) >> 3)
#define P565(r, g, b) (((b) >> 3) << 11 | ((g) >> 2) << 5 | (r) >> 3)
#define P4444(r, g, b, a) (((a) >> 4) << 12 | ((b) >> 4) << 8 | ((g) >> 4) << 4 | (r) >> 4)

void Gfx_RecolorClut(void *tex, int mode, void *dst, void *src)
{
    int r, g, b;
    switch (((Tex *)tex)->clut->format) {
    case 3: {
        Rgba *color = (Rgba *)src;
        Rgba *d = (Rgba *)dst;
        switch (g_RecolorMode) {
        case 1:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (color[i].r == 0 && color[i].g == 0xFF && color[i].b == 0) {
                    ((int *)d)[i] = 0;
                } else {
                    d[i].r = g_RecolorColor.r;
                    d[i].g = g_RecolorColor.g;
                    d[i].b = g_RecolorColor.b;
                    d[i].a = color[i].a;
                }
            }
            break;
        case 2:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                r = color[i].r;
                g = color[i].g;
                b = color[i].b;
                if (r == 0 && g == 0xFF && b == 0) {
                    ((int *)d)[i] = 0;
                } else {
                    float lum = LUM(r, g, b);
                    d[i].r = (unsigned char)(lum * (240.0f / 255.0f));
                    d[i].g = (unsigned char)(lum * (200.0f / 255.0f));
                    d[i].b = (unsigned char)(lum * (145.0f / 255.0f));
                    d[i].r = MIX(d[i].r, color[i].r);
                    d[i].g = MIX(d[i].g, color[i].g);
                    d[i].b = MIX(d[i].b, color[i].b);
                    d[i].a = color[i].a;
                }
            }
            break;
        case 3: {
            Rgba c;
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                r = color[i].r;
                g = color[i].g;
                b = color[i].b;
                if (r == 0 && g == 0xFF && b == 0) {
                    ((int *)d)[i] = 0;
                } else {
                    c.b = c.g = c.r = (unsigned char)LUM(r, g, b);
                    d[i].r = MIX(c.r, color[i].r);
                    d[i].g = MIX(c.g, color[i].g);
                    d[i].b = MIX(c.b, color[i].b);
                    d[i].a = color[i].a;
                }
            }
            break;
        }
        }
        break;
    }
    case 1: {
        short *s = (short *)src;
        short *d = (short *)dst;
        switch (g_RecolorMode) {
        case 1:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                d[i] = (s[i] == 0x83E0 || s[i] == 0x3E0)
                           ? 0
                           : P5551(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r, s[i] >> 15 & 1);
            }
            break;
        case 2:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0x83E0 || s[i] == 0x3E0) {
                    d[i] = 0;
                } else {
                    int r = s[i] & 0x1F;
                    int b = s[i] >> 10 & 0x1F;
                    int g = s[i] >> 5 & 0x1F;
                    float lum = LUM(r, g, b);
                    unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                    unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                    unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                    unsigned char nr = MIX(tr, r);
                    unsigned char ng = MIX(tg, g);
                    unsigned char nb = MIX(tb, b);
                    d[i] = P5551(nr, ng, nb, s[i] >> 15 & 1);
                }
            }
            break;
        case 3:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0x83E0 || s[i] == 0x3E0) {
                    d[i] = 0;
                } else {
                    float lum = LUM((s[i] & 0x1F), (s[i] >> 5 & 0x1F), (s[i] >> 10 & 0x1F));
                    unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0x1F));
                    unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 5 & 0x1F));
                    unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 10 & 0x1F));
                    d[i] = P5551(nr, ng, nb, s[i] >> 15 & 1);
                }
            }
            break;
        }
        break;
    }
    case 0: {
        short *s = (short *)src;
        short *d = (short *)dst;
        switch (g_RecolorMode) {
        case 1:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                d[i] = (s[i] == 0x7E0) ? 0 : P565(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r);
            }
            break;
        case 2:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0x7E0) {
                    d[i] = 0;
                } else {
                    int r = s[i] & 0x1F;
                    int b = s[i] >> 11 & 0x1F;
                    int g = s[i] >> 5 & 0x3F;
                    float lum = LUM(r, g, b);
                    unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                    unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                    unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                    unsigned char nr = MIX(tr, r);
                    unsigned char ng = MIX(tg, g);
                    unsigned char nb = MIX(tb, b);
                    d[i] = P565(nr, ng, nb);
                }
            }
            break;
        case 3:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0x7E0) {
                    d[i] = 0;
                } else {
                    float lum = LUM((s[i] & 0x1F), (s[i] >> 5 & 0x3F), (s[i] >> 11 & 0x1F));
                    unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0x1F));
                    unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 5 & 0x3F));
                    unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 11 & 0x1F));
                    d[i] = P565(nr, ng, nb);
                }
            }
            break;
        }
        break;
    }
    case 2: {
        unsigned short *s = (unsigned short *)src;
        unsigned short *d = (unsigned short *)dst;
        switch (g_RecolorMode) {
        case 1:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                d[i] = (s[i] == 0xF0F0 || s[i] == 0xF0)
                           ? 0
                           : P4444(g_RecolorColor.r, g_RecolorColor.g, g_RecolorColor.b, (s[i] >> 12 & 0xF) << 4);
            }
            break;
        case 2:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0xF0F0 || s[i] == 0xF0) {
                    d[i] = 0;
                } else {
                    int r = s[i] & 0xF;
                    int b = s[i] >> 8 & 0xF;
                    int g = s[i] >> 4 & 0xF;
                    float lum = LUM(r, g, b);
                    unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                    unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                    unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                    unsigned char nr = MIX(tr, r);
                    unsigned char ng = MIX(tg, g);
                    unsigned char nb = MIX(tb, b);
                    d[i] = P4444(nr, ng, nb, s[i] >> 12 & 0xF);
                }
            }
            break;
        case 3:
            for (int i = 0; i < ((Tex *)tex)->clut->count; i++) {
                if (s[i] == 0xF0F0 || s[i] == 0xF0) {
                    d[i] = 0;
                } else {
                    float lum = LUM((s[i] & 0xF), (s[i] >> 4 & 0xF), (s[i] >> 8 & 0xF));
                    unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0xF));
                    unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 4 & 0xF));
                    unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 8 & 0xF));
                    d[i] = P4444(nr, ng, nb, s[i] >> 12 & 0xF);
                }
            }
            break;
        }
        break;
    }
    }
}

void Gfx_SetLinearFilter(void)
{
    sceGuTexFilter(1, 1);
}

void Gfx_SetNearestFilter(void)
{
    sceGuTexFilter(0, 0);
}

void Gfx_SetRecolorMode1(void)
{
    g_RecolorMode = 1;
}

void Gfx_ClearRecolorMode(void)
{
    g_RecolorMode = -1;
}

void Gfx_BindTexture(TexRef *texRef, int mode, int arg2)
{
    int *cur = &g_CurrentBlend;
    int newBlend = mode & 0xFF00;
    if (texRef) {
        if (texRef->flags & 4) {
            if (g_RecolorMode != -1) {
                void *p = func_089966EC(0x10, TexRef_GetClutSize(texRef));
                if (p) {
                    if (texRef->flags & 4)
                        Gfx_RecolorClut(((Tex *)texRef->texture), 0xFF, p, ((Tex *)texRef->texture)->clut->colors);
                    sceGuClutMode(((Tex *)texRef->texture)->clut->format, 0, 0xFF, 0);
                    sceGuClutLoad(TexRef_GetClutBlocks(texRef), p);
                }
            } else {
                sceGuClutMode(((Tex *)texRef->texture)->clut->format, 0, 0xFF, mode & 0xFF);
                sceGuClutLoad(TexRef_GetClutBlocks(texRef), ((Tex *)texRef->texture)->clut->colors);
            }
        } else if (!(texRef->flags & 2)) {
            if (texRef->flags & 1) {
                sceGuClutMode(2, 0, 0xFF, 0);
                sceGuClutLoad(1, D_08A29810);
            }
        }
    }
    if (newBlend != g_CurrentBlend) {
        g_CurrentBlend = newBlend;
        switch (newBlend) {
        case 0x100:
            sceGuBlendFunc(0, 2, 10, 0, -1);
            break;
        case 0x200:
            sceGuBlendFunc(2, 2, 10, 0, -1);
            break;
        case 0x300:
            sceGuBlendFunc(1, 2, 0, 0, 0);
            break;
        default:
            sceGuBlendFunc(0, 2, 3, 0, 0);
            break;
        }
    }
}

void Gfx_DrawDisc(void *a0, Vec3 *a1, Vec3WA *segsArg, unsigned int centerCol, unsigned int edgeCol, float radius)
{
    int segs = (int)segsArg;
    float theta = 0.0f;
    struct TexColorVertex *vertex = (struct TexColorVertex *)sceGuGetMemory((segs + 2) * sizeof(struct TexColorVertex));
    float da;
    int i;
    vertex[0].color = centerCol;
    vertex[0].u = theta;
    vertex[0].v = theta;
    vertex[0].x = a1->x;
    vertex[0].y = a1->y;
    vertex[0].z = a1->z;
    da = 360.0f / (float)segs;
    for (i = segs + 1; i > 0; i--) {
        struct Vec4A pt;
        float rad = theta * 0.017453292f;
        pt.x = cosf(rad) * radius;
        pt.y = 0.0f;
        pt.z = sinf(rad) * radius;
        pt.w = 1.0f;
        if (a0) {
            Vfpu_Mat4TransformVec4(&pt, a0, &pt);
        }
        vertex[i].x = pt.x + a1->x;
        vertex[i].y = pt.y + a1->y;
        vertex[i].z = pt.z + a1->z;
        vertex[i].color = edgeCol;
        vertex[i].u = 0.0f;
        vertex[i].v = 0.0f;
        theta = da + theta;
    }
    sceGuDrawArray(5, (void *)0x19F, segs + 2, 0, vertex);
}
