#include "game/addr.h"
#include "game/unsized.h"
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
#include "game/rect.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"
#include "game/vram.h"
#include "game/gfx_cmd.h"

extern "C" {
extern int g_VblankCount;
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelDelayThreadCB(unsigned int);
extern int sceDisplayWaitVblankStartCB(void);
extern void func_0899E8F4(int, void (*)(void), Addr);
extern void scePowerSetClockFrequency630(int, int, int);
extern int g_ClearColor;
extern int g_ClearDepth;
extern int g_ClearStencil;
extern float g_ScreenWidth;
extern float g_PerspectiveHeight;
extern float g_ScreenAspect;
extern int D_08A29810[UNSIZED];
void *func_089966EC(int, int);
extern const int D_089BE070[];
}

void Gfx_PushScissorRect(float dx, float dy, float height, float width, Addr layer, Addr priority)
{
    Rect r;
    r.x = 0;
    r.y = 0;
    r.w = (int)width;
    r.h = (int)height;
    GfxCmd_PushScissor(dx, dy, &r, layer, priority);
}

void Gfx_PushScreenScissor(void *layer, void *priority)
{
    // Original bug: height comes before width, so this leaves only 272 of the 480 columns.
    Gfx_PushScissorRect(0.0f, 0.0f, 480.0f, 272.0f, (Addr)layer, (Addr)priority);
}

void Gfx_OnVblank(void)
{
    g_VblankCount++;
    g_FrameVblanks++;
}

void Gfx_WaitVblank(int frames)
{
    sceKernelDelayThread(1);
    while (g_FrameVblanks < frames - 1)
        sceKernelDelayThreadCB(1);
    sceDisplayWaitVblankStartCB();
    Gfx_CountLostFrames();
}

void Gfx_CountLostFrames(void)
{
    int lost = 0;
    if (g_FrameVblanks - 2)
        lost = g_FrameVblanks + g_LostFrames - 2;
    g_LostFrames = lost;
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
    GfxLight light;
    RenderQueue_Init();
    Gfx_InitMatrixStack();
    sceGuInit();
    sceGuStart(0, g_GuDisplayList, 0x80000);
    sceGuDrawBuffer(GU_FORMAT_5551, 0, 0x200);
    sceGuDispBuffer(0x1E0, 0x110, (void *)VRAM_FRAME1, 0x200);
    sceGuDepthBuffer((void *)VRAM_DEPTH, 0x200);
    sceGuOffset(0x710, 0x778);
    sceGuViewport(0x800, 0x800, 0x1E0, 0x110);
    sceGuDepthRange(0xC350, 0x2710);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GREATER_EQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    Gfx_ResetState();
    light.index = 0;
    light.components = 2;
    light.type = 0;
    light.color = -1;
    light.x = 1.0f;
    light.y = -1.0f;
    light.z = 0.0f;
    Gfx_SetLight(&light);
    light.index = 1;
    Gfx_SetLight(&light);
    light.index = 2;
    Gfx_SetLight(&light);
    light.index = 3;
    Gfx_SetLight(&light);
    // Original bug: passes states instead of indices 0 to 3, so all four turn off light 0.
    Gfx_EnableLight(GU_LIGHT0, 0);
    Gfx_EnableLight(GU_LIGHT1, 0);
    Gfx_EnableLight(GU_LIGHT2, 0);
    Gfx_EnableLight(GU_LIGHT3, 0);
    sceGuEnable(GU_LIGHTING);
    sceGuFog(14.5f, 25.0f, 0xFFFFFF);
    sceGuAmbient((int *)0xFF9B9B9B);
    sceGuAmbientColor(0x808080);
    Vfpu_Mat4Identity(g_ViewMatrix);
    Gfx_SetViewMatrix((const float *)g_ViewMatrix);
    Gfx_SetPerspective(0.7853982f, 480.0f, 272.0f, g_NearPlane, g_FarPlane);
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

void Gfx_EnableLight(unsigned char index, unsigned char enable)
{
    int state = GU_LIGHT0;
    if (index == 1)
        state = GU_LIGHT1;
    else if (index == 2)
        state = GU_LIGHT2;
    else if (index == 3)
        state = GU_LIGHT3;
    if (enable)
        sceGuEnable(state);
    else
        sceGuDisable(state);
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

void Gfx_SetClearValues(int color, int depth, int stencil)
{
    sceGuClearColor(color);
    g_ClearColor = color;
    sceGuClearDepth(depth);
    g_ClearDepth = depth;
    sceGuClearStencil(stencil);
    g_ClearStencil = stencil;
}

void Gfx_SetWorldMatrix(const void *matrix)
{
    sceGuSetMatrix(GU_MATRIX_WORLD, (const float *)matrix);
}

void Gfx_SetProjectionMatrix(const float *matrix)
{
    sceVfpuMemcpy((unsigned int *)g_ProjectionMatrix, (const unsigned int *)matrix, 0x40);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, matrix);
}

void Gfx_SetViewMatrix(const float *matrix)
{
    sceVfpuMemcpy((unsigned int *)g_ViewMatrix, (const unsigned int *)matrix, 0x40);
    sceGuSetMatrix(GU_MATRIX_VIEW, matrix);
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
        Mat4 identity;
        Vfpu_Mat4Identity(&identity);
        Gfx_SetWorldMatrix(&identity);
    }
}

void Gfx_PushMatrix(Mat4 *matrix)
{
    if (g_MatrixStackTop < g_MatrixStack + 32) {
        g_MatrixStackTop++;
        sceVfpuMemcpy((unsigned int *)g_MatrixStackTop, (const unsigned int *)matrix, 0x40);
        Gfx_SetWorldMatrix(matrix);
    } else {
        Gfx_SetWorldMatrix(matrix);
    }
}

void Gfx_SetPerspective(float fov, float width, float height, float zNear, float zFar)
{
    float c, s, cot, asp, invDepth, sum;
    g_ScreenWidth = width;
    g_PerspectiveHeight = height;
    g_ScreenAspect = width / height;
    g_NearPlane = zNear;
    g_FarPlane = zFar;
    c = cosf(fov * 0.5f);
    s = sinf(fov * 0.5f);
    cot = c / s;
    asp = 1.0f / g_ScreenAspect;
    invDepth = 1.0f / (zNear - zFar);
    sum = zNear + zFar;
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
    g_ProjectionMatrix[10] = invDepth * sum;
    g_ProjectionMatrix[11] = -1.0f;
    g_ProjectionMatrix[12] = 0.0f;
    g_ProjectionMatrix[13] = 0.0f;
    g_ProjectionMatrix[14] = 2.0f * zNear * zFar * invDepth;
    g_ProjectionMatrix[15] = 0.0f;
    Gfx_SetProjectionMatrix(g_ProjectionMatrix);
}

void Gfx_FlushDisplayLists(void)
{
    int *mainBuf = (int *)g_MainDrawBuffer;
    int *overlayBuf;
    RenderQueue_Run(mainBuf);
    overlayBuf = (int *)g_OverlayDrawBuffer;
    RenderQueue_Run(overlayBuf);
    g_MainDrawQueue = (char *)mainBuf;
    mainBuf[0] = 0;
    g_OverlayDrawQueue = (char *)overlayBuf;
    overlayBuf[0] = 0;
}

void Gfx_RotatePoint(float *x, float *y, float angle)
{
    float c = Vfpu_Cosf(angle);
    float s = Vfpu_Sinf(angle);
    float nx = *x * c - *y * s;
    float ny = *x * s + *y * c;
    *x = nx;
    *y = ny;
}

void Gfx_SetRecolorSepia(void)
{
    g_RecolorMode = GFX_RECOLOR_SEPIA;
}

void Gfx_SetRecolorGray(void)
{
    g_RecolorMode = GFX_RECOLOR_GRAY;
}

void *Gfx_UseTexture(unsigned int id)
{
    void *texRef;
    if (id == g_CurrentTextureId)
        return (void *)AS_POINTER(g_CurrentTexture);
    texRef = TexBank_GetImage(id);
    if (!texRef)
        return 0;
    TexRef_BindImage((TexRef *)texRef, id);
    g_CurrentTexture = (Addr)texRef;
    g_CurrentTextureId = id;
    return texRef;
}

int Gfx_DrawPoly(TexColorVertex *src, float dx, float dy, Addr blend, int flip, int texture, int layer, int priority)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, priority);
        cmd->type = GFX_CMD_POLY;
        cmd->vertices = sceGuGetMemory(0x60);
        memcpy(cmd->vertices, src, 0x60);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = blend;
        cmd->flip = flip;
        cmd->texture = texture;
        Gfx_FlipQuad(cmd->vertices, flip);
        return 1;
    }
    return 0;
}

int Gfx_DrawCircle(float centerX, float centerY, float scaleX, float scaleY, float radius, int segments, int color,
    int blend, int texture, int layer, int priority)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_CIRCLE;
    cmd->centerX = centerX;
    cmd->centerY = centerY;
    cmd->scaleX = scaleX;
    cmd->scaleY = scaleY;
    cmd->radius = radius;
    cmd->segments = segments;
    cmd->texture = texture;
    cmd->blend = blend;
    cmd->edgeColor = color;
    cmd->centerColor = color;
    return 1;
}

int Gfx_DrawCircleGradient(float centerX, float centerY, float scaleX, float scaleY, float radius, int segments,
    int centerColor, int edgeColor, int blend, int texture, int layer, int priority)
{
    GfxCircleCmd *cmd = (GfxCircleCmd *)GfxCmd_New(0x30);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_CIRCLE;
    cmd->centerX = centerX;
    cmd->centerY = centerY;
    cmd->scaleX = scaleX;
    cmd->scaleY = scaleY;
    cmd->radius = radius;
    cmd->segments = segments;
    cmd->texture = texture;
    cmd->blend = blend;
    cmd->centerColor = centerColor;
    cmd->edgeColor = edgeColor;
    return 1;
}

int Gfx_DrawRing(float centerX, float centerY, float scaleX, float scaleY, float radius, float radius2, int segments,
    int color, int blend, int texture, int layer, int priority)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_RING;
    cmd->centerX = centerX;
    cmd->centerY = centerY;
    cmd->scaleX = scaleX;
    cmd->scaleY = scaleY;
    cmd->radius = radius;
    cmd->radius2 = radius2;
    cmd->segments = segments;
    cmd->texture = texture;
    cmd->blend = blend;
    cmd->color2 = color;
    cmd->color = color;
    // Original bug: 0 means failure everywhere else.
    return 0;
}

int Gfx_DrawRingGradient(float centerX, float centerY, float scaleX, float scaleY, float radius, float radius2,
    int segments, int color, int color2, int blend, int texture, int layer, int priority)
{
    GfxRingCmd *cmd = (GfxRingCmd *)GfxCmd_New(0x34);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_RING;
    cmd->centerX = centerX;
    cmd->centerY = centerY;
    cmd->scaleX = scaleX;
    cmd->scaleY = scaleY;
    cmd->radius = radius;
    cmd->radius2 = radius2;
    cmd->segments = segments;
    cmd->texture = texture;
    cmd->blend = blend;
    cmd->color = color;
    cmd->color2 = color2;
    // Same mistake as in Gfx_DrawRing.
    return 0;
}

int Gfx_DrawTriangle(float dx, float dy, TexColorVertex *src, int blend, int flip, int texture, int layer, int priority)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, priority);
        cmd->type = GFX_CMD_TRIANGLE;
        cmd->vertices = sceGuGetMemory(0x48);
        memcpy(cmd->vertices, src, 0x48);
        for (i = 0; i < 3; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = blend;
        cmd->flip = flip;
        cmd->texture = texture;
        // Original bug: swaps with a fourth vertex, which lies behind the 0x48 bytes of the triangle.
        Gfx_FlipQuad(cmd->vertices, flip);
        return 1;
    }
    return 0;
}

int Gfx_DrawSprite(float x, float y, float scaleX, float scaleY, float rotation, int color, int blend, int flip,
    int tex, int layer, int priority)
{
    TexRef *texture = TexBank_GetImage(tex);
    GfxQuadCmd *cmd;
    if (texture == 0 || (texture->texture->image->flags & 1) == 0)
        return 0;
    cmd = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (cmd) {
        float halfWidth;
        float halfHeight;
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, priority);
        cmd->type = GFX_CMD_TILED_IMAGE;
        halfWidth = (float)texture->halfWidth * scaleX;
        halfHeight = (float)texture->halfHeight * scaleY;
        cmd->vertices[0].x = -halfWidth;
        cmd->vertices[0].y = -halfHeight;
        cmd->vertices[1].x = halfWidth;
        cmd->vertices[1].y = -halfHeight;
        cmd->vertices[2].x = -halfWidth;
        cmd->vertices[2].y = halfHeight;
        cmd->vertices[3].x = halfWidth;
        cmd->vertices[3].y = halfHeight;
        for (i = 0; i < 4; i++)
            Gfx_RotatePoint(&cmd->vertices[i].x, &cmd->vertices[i].y, rotation);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].color = color;
            cmd->vertices[i].x += x;
            cmd->vertices[i].y += y;
        }
        cmd->offsetX = 0.0f;
        cmd->offsetY = 0.0f;
        cmd->flip = flip;
        cmd->blend = blend;
        cmd->texture = tex;
        Gfx_FlipQuad(cmd->vertices, cmd->flip);
        return 1;
    }
    return 0;
}

int Gfx_DrawTiledImage(float x, float y, TexColorVertex *src, int blend, int flip, int id, int layer, int priority)
{
    struct TexRef *texture = TexBank_GetImage(id);
    struct GfxQuadCmd *cmd;
    if (!texture || !(texture->texture->image->flags & 1))
        return 0;
    cmd = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_TILED_IMAGE;
    memcpy(&cmd->vertices, src, 0x60);
    cmd->offsetX = x;
    cmd->offsetY = y;
    cmd->blend = blend;
    cmd->flip = flip;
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
    case GFX_FLIP_HORIZONTAL:
        SWAP(texColorVertex[0], texColorVertex[1]);
        SWAP(texColorVertex[2], texColorVertex[3]);
        break;
    case GFX_FLIP_VERTICAL:
        SWAP(texColorVertex[0], texColorVertex[2]);
        SWAP(texColorVertex[1], texColorVertex[3]);
        break;
    case GFX_FLIP_BOTH:
        SWAP(texColorVertex[0], texColorVertex[3]);
        SWAP(texColorVertex[1], texColorVertex[2]);
        break;
    }
}

#define LUM(r, g, b) ((r) * 0.299f + (g) * 0.587f + (b) * 0.114f)
// Original bug: parts of the 16-bit formats keep 3 to 6 bits here but are packed as if they had 8,
// so the sepia and gray colors come out almost black.
#define MIX(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255)
#define MIXF(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255.0f)
#define P5551(r, g, b, a) ((a) << 15 | ((b) >> 3) << 10 | ((g) >> 3) << 5 | (r) >> 3)
#define P565(r, g, b) (((b) >> 3) << 11 | ((g) >> 2) << 5 | (r) >> 3)
#define P4444(r, g, b, a) (((a) >> 4) << 12 | ((b) >> 4) << 8 | ((g) >> 4) << 4 | (r) >> 4)

void Gfx_RecolorClut(void *tex, int mode, void *dst, void *src)
{
    int r, g, b;
    switch (((Texture *)tex)->palette->format) {
    case GU_FORMAT_8888: {
        Rgba *color = (Rgba *)src;
        Rgba *d = (Rgba *)dst;
        switch (g_RecolorMode) {
        case GFX_RECOLOR_FILL:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
        case GFX_RECOLOR_SEPIA:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
        case GFX_RECOLOR_GRAY: {
            Rgba c;
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
    case GU_FORMAT_5551: {
        short *s = (short *)src;
        short *d = (short *)dst;
        switch (g_RecolorMode) {
        case GFX_RECOLOR_FILL:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
                // Original bug: red and blue are swapped here, but not in the 8888 and 4444 formats.
                d[i] = (s[i] == 0x83E0 || s[i] == 0x3E0)
                           ? 0
                           : P5551(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r, s[i] >> 15 & 1);
            }
            break;
        case GFX_RECOLOR_SEPIA:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
        case GFX_RECOLOR_GRAY:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
    case GU_FORMAT_565: {
        short *s = (short *)src;
        short *d = (short *)dst;
        switch (g_RecolorMode) {
        case GFX_RECOLOR_FILL:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
                // Original bug: red and blue are swapped here as well.
                d[i] = (s[i] == 0x7E0) ? 0 : P565(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r);
            }
            break;
        case GFX_RECOLOR_SEPIA:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
        case GFX_RECOLOR_GRAY:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
    case GU_FORMAT_4444: {
        unsigned short *s = (unsigned short *)src;
        unsigned short *d = (unsigned short *)dst;
        switch (g_RecolorMode) {
        case GFX_RECOLOR_FILL:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
                d[i] = (s[i] == 0xF0F0 || s[i] == 0xF0)
                           ? 0
                           : P4444(g_RecolorColor.r, g_RecolorColor.g, g_RecolorColor.b, (s[i] >> 12 & 0xF) << 4);
            }
            break;
        case GFX_RECOLOR_SEPIA:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
        case GFX_RECOLOR_GRAY:
            for (int i = 0; i < ((Texture *)tex)->palette->count; i++) {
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
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
}

void Gfx_SetNearestFilter(void)
{
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
}

void Gfx_SetRecolorFill(void)
{
    g_RecolorMode = GFX_RECOLOR_FILL;
}

void Gfx_ClearRecolorMode(void)
{
    g_RecolorMode = GFX_RECOLOR_OFF;
}

void Gfx_BindTexture(TexRef *texRef, int mode, int arg2)
{
    int *cur = &g_CurrentBlend;
    int newBlend = mode & 0xFF00;
    if (texRef) {
        if (texRef->flags & TEX_REF_TEXTURE) {
            if (g_RecolorMode != GFX_RECOLOR_OFF) {
                void *buffer = func_089966EC(0x10, TexRef_GetClutSize(texRef));
                if (buffer) {
                    if (texRef->flags & TEX_REF_TEXTURE)
                        Gfx_RecolorClut(texRef->texture, 0xFF, buffer, texRef->texture->palette->colors);
                    sceGuClutMode(texRef->texture->palette->format, 0, 0xFF, 0);
                    sceGuClutLoad(TexRef_GetClutBlocks(texRef), buffer);
                }
            } else {
                sceGuClutMode(texRef->texture->palette->format, 0, 0xFF, mode & 0xFF);
                sceGuClutLoad(TexRef_GetClutBlocks(texRef), texRef->texture->palette->colors);
            }
        } else if (!(texRef->flags & TEX_REF_SCREEN)) {
            if (texRef->flags & TEX_REF_FIXED_CLUT) {
                sceGuClutMode(GU_FORMAT_4444, 0, 0xFF, 0);
                sceGuClutLoad(1, D_08A29810);
            }
        }
    }
    if (newBlend != g_CurrentBlend) {
        g_CurrentBlend = newBlend;
        switch (newBlend) {
        case GFX_BLEND_ADD:
            sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
            break;
        case GFX_BLEND_SUBTRACT:
            sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, -1);
            break;
        case GFX_BLEND_SUBTRACT_SCREEN:
            sceGuBlendFunc(GU_SUBTRACT, GU_SRC_ALPHA, GU_OTHER_COLOR, 0, 0);
            break;
        default:
            sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
            break;
        }
    }
}

void Gfx_DrawDisc(void *matrix, Vec3 *center, int segments, unsigned int centerCol, unsigned int edgeCol, float radius)
{
    float theta = 0.0f;
    struct TexColorVertex *vertex =
        (struct TexColorVertex *)sceGuGetMemory((segments + 2) * sizeof(struct TexColorVertex));
    float stepDeg;
    int i;
    vertex[0].color = centerCol;
    vertex[0].u = theta;
    vertex[0].v = theta;
    vertex[0].x = center->x;
    vertex[0].y = center->y;
    vertex[0].z = center->z;
    stepDeg = 360.0f / (float)segments;
    for (i = segments + 1; i > 0; i--) {
        struct Vec4A pt;
        float rad = theta * 0.017453292f;
        pt.x = cosf(rad) * radius;
        pt.y = 0.0f;
        pt.z = sinf(rad) * radius;
        pt.w = 1.0f;
        if (matrix) {
            Vfpu_Mat4TransformVec4(&pt, matrix, &pt);
        }
        vertex[i].x = pt.x + center->x;
        vertex[i].y = pt.y + center->y;
        vertex[i].z = pt.z + center->z;
        vertex[i].color = edgeCol;
        vertex[i].u = 0.0f;
        vertex[i].v = 0.0f;
        theta = stepDeg + theta;
    }
    sceGuDrawArray(GU_TRIANGLE_FAN, (void *)GU_VERTEX_TEXTURED, segments + 2, 0, vertex);
}

void Gfx_ResetState(void)
{
    sceGuEnable(GU_BLEND);
    sceGuScissor(0, 0, 480, 272);
    sceGuSetStatus(GU_SCISSOR_TEST, 1);
    sceGuEnable(GU_TEXTURE);
    sceGuShadeModel(1);
    sceGuSetDither(D_089BE070);
    sceGuEnable(GU_DITHER);
    sceGuColorMaterial(0xB);
    sceGuFrontFace(1);
    sceGuEnable(GU_CULL_FACE);
    sceGuTexMode(GU_FORMAT_5551, 1, 0, 0);
    sceGuTexFilter(GU_LINEAR_MIPMAP_NEAREST, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGBA);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuTexMapMode(0, 0, 0);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    sceGuAlphaFunc(GU_GREATER, 0, 0xFF);
    sceGuEnable(GU_ALPHA_TEST);
    sceGuTexOffset(0, 0);
}
