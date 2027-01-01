#include "game/ref.h"
#include "game/addr.h"
#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"
#include "game/gfx_cmds.h"
#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/psp_funcs.h"
#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_bank_globals.h"
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/gu.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern REF_FUNCTION(void, g_GfxCmdHandlers[], (GfxCmd *));
}

int GfxCmd_Init(int bufferSize, int layerCount, int priorityCount)
{
    int i;
    TexBankEntry *bankEntry;
    if (g_GfxCmdBuffer != 0) {
        return 0;
    }
#ifdef CCC_PORT
    bufferSize += bufferSize / 4;
#endif
    g_GfxCmdBuffer = (char *)Mem_NewArray(bufferSize);
    memset(g_GfxCmdBuffer, 0, bufferSize);
    g_GfxCmdBufferSize = bufferSize;
    g_GfxLayerCount = layerCount;
    g_GfxPriorityCount = priorityCount;
    g_GfxCmdBufferUsed = 0;
    g_GfxLists = (GfxCmdList *)Mem_NewArray(layerCount * 8);
    for (i = 0; i < layerCount; i++) {
        g_GfxLists[i].heads = (GfxCmdLink *)Mem_NewArray(priorityCount * 8);
        g_GfxLists[i].tails = (REF(GfxCmdLink) *)Mem_NewArray(priorityCount * 4);
        memset(g_GfxLists[i].heads, 0, priorityCount * 8);
        memset(g_GfxLists[i].tails, 0, priorityCount * 4);
    }
    g_GfxBackLists = (GfxCmdList *)Mem_NewArray(layerCount * 8);
    for (i = 0; i < layerCount; i++) {
        g_GfxBackLists[i].heads = (GfxCmdLink *)Mem_NewArray(priorityCount * 8);
        g_GfxBackLists[i].tails = (REF(GfxCmdLink) *)Mem_NewArray(priorityCount * 4);
        memset(g_GfxBackLists[i].heads, 0, priorityCount * 8);
        memset(g_GfxBackLists[i].tails, 0, priorityCount * 4);
    }
    for (i = 0; i < 0x400; i++) {
        g_TexBankSlots[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        g_TexBankEntries[i].id = -1;
        g_TexBankEntries[i].textures = (void *)0;
    }
    PrimFilter_InitBuffer();
    bankEntry = (TexBankEntry *)TexBank_New(1, 4);
    ((TexRef *)bankEntry->textures)[0].flags = TEX_REF_SCREEN;
    ((TexRef *)bankEntry->textures)[1].flags = TEX_REF_SCREEN;
    ((TexRef *)bankEntry->textures)[2].flags = TEX_REF_SCREEN;
    ((TexRef *)bankEntry->textures)[3].flags = TEX_REF_PRIM_FILTER;
    return 1;
}

void *GfxCmd_New(int size)
{
    char *ptr;
#ifdef CCC_PORT
    size += WIDE_MARK_SIZE;
#endif
    size = (size + 3) & ~3;
    if (g_GfxCmdBufferUsed + size >= g_GfxCmdBufferSize)
        return 0;
    ptr = g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    g_GfxCmdBufferUsed += size;
#ifdef CCC_PORT
    return Wide_Mark(ptr);
#endif
    return ptr;
}

int GfxCmd_Push(GfxCmd *gfxCmd, Addr layer, Addr priority)
{
    if (priority < 0) {
        int i = abs(priority);
        g_GfxBackLists[layer].tails[i]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxBackLists[layer].tails[i] = (GfxCmdLink *)gfxCmd;
    } else {
        g_GfxLists[layer].tails[priority]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxLists[layer].tails[priority] = (GfxCmdLink *)gfxCmd;
    }
    return 1;
}

void GfxCmd_RunLayer(int layer, int back)
{
    GfxCmdList *bank;
    GfxCmd *node;
    int i;
    bank = back ? g_GfxBackLists : g_GfxLists;
    for (i = 0; i < g_GfxPriorityCount; i++) {
        for (node = bank[layer].heads[i].next; node; node = node->next) {
#ifdef CCC_PORT
            if (Wide_Place(node))
#endif
                g_GfxCmdHandlers[node->type](node);
        }
    }
#ifdef CCC_PORT
    Wide_EndPlaces();
#endif
}

int GfxCmd_PushSprite(float centerX, float centerY, float scaleX, float scaleY, float rotation, int color, int blend,
    int flip, int texture, int layer, int priority)
{
    GfxSpriteCmd *cmd = (GfxSpriteCmd *)GfxCmd_New(0x2C);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, priority);
    cmd->type = GFX_CMD_SPRITE;
    cmd->centerX = centerX;
    cmd->centerY = centerY;
    cmd->scaleX = scaleX;
    cmd->scaleY = scaleY;
    cmd->rotation = rotation;
    cmd->blend = blend;
    cmd->flip = flip;
    cmd->texture = texture;
    cmd->color = color;
    return 1;
}

static inline void ClampI(int *v, int lo, int hi)
{
    *v = *v < lo ? lo : (*v > hi ? hi : *v);
}

struct GfxBounds {
    int x0, y0, x1, y1;
};

int GfxCmd_PushScissor(float dx, float dy, Rect *rect, Addr layer, Addr priority)
{
    GfxRectCmd *cmd = (GfxRectCmd *)GfxCmd_New(0x18);
    if (cmd) {
        GfxCmd_Push((GfxCmd *)cmd, layer, priority);
        cmd->type = GFX_CMD_SCISSOR;
        {
            int x0 = ((GfxBounds *)rect)->x0 + (int)dx, y0 = ((GfxBounds *)rect)->y0 + (int)dy,
                x1 = ((GfxBounds *)rect)->x1 + (int)dx, y1 = ((GfxBounds *)rect)->y1 + (int)dy;
            cmd->x0 = x0;
            cmd->y0 = y0;
            cmd->x1 = x1;
            cmd->y1 = y1;
        }
        ClampI(&cmd->x0, 0, 0x1E0);
        ClampI(&cmd->x1, 0, 0x1E0);
        ClampI(&cmd->y0, 0, 0x110);
        ClampI(&cmd->y1, 0, 0x110);
        return 1;
    }
    return 0;
}

int GfxCmd_PushCallback(Addr value, int layer, int priority)
{
    GfxCmd *cmd = (GfxCmd *)GfxCmd_New(0xC);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, priority);
    cmd->type = GFX_CMD_CALLBACK;
    cmd->value = value;
    return 1;
}

struct CallbackCmd {
    int a, b;
    REF_FUNCTION(void, fn, (void));
};

int GfxCmd_RunCallback(void *callbackArg)
{
    CallbackCmd *callback = (CallbackCmd *)callbackArg;
    callback->fn();
    return 1;
}

int GfxCmd_PushRecolor(int value, int layer, int priority)
{
    GfxCmd *cmd = (GfxCmd *)GfxCmd_New(0xC);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, priority);
    cmd->type = GFX_CMD_RECOLOR;
    cmd->value = value;
    return 1;
}

int GfxCmd_RunRecolor(GfxCmd *gfxCmd)
{
    (*(int *)&g_RecolorColor) = gfxCmd->value;
    return 1;
}

void GfxCmd_BeginState(void)
{
    sceGuDisable(GU_STENCIL_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDepthMask(1);
    sceGuDisable(GU_DITHER);
    sceGuDisable(GU_CULL_FACE);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexFunc(GU_MODULATE, GU_RGBA);
    sceGuShadeModel(1);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuEnable(GU_BLEND);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
    Gfx_BindTexture(0, -1, -0x1);
    g_CurrentTextureId = 0xffffffff;
    g_CurrentTexture = 0;
    g_CurrentBlend = 0xffffffff;
}

void GfxCmd_FlushStub(void)
{
}

void GfxCmd_FlushBack(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    Addr savedStatus = (Addr)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 1);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)savedStatus);
}

void GfxCmd_FlushFront(void)
{
    int i;
    Addr savedStatus;
    PrimFilter_Capture();
    savedStatus = (Addr)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 0);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)savedStatus);
}

int GfxCmd_RunPoly(GfxPolyCmd *gfxPolyCmd)
{
    int texId;
    int texId2;
    Addr texRef;

    texRef = (Addr)Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture((TexRef *)texRef, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (texRef == 0) {
        sceGuDisable(GU_TEXTURE);
    }
    texId = gfxPolyCmd->texture;
    if (texId == GFX_TEXTURE_SCREEN) {
        sceGuTexFunc(GU_MODULATE, GU_RGB);
    } else if (texId == GFX_TEXTURE_PRIM_FILTER) {
        sceGuTexFilter(GU_LINEAR, GU_LINEAR);
        sceGuTexFunc(GU_MODULATE, GU_RGB);
    }
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, gfxPolyCmd->vertices);
    texId2 = gfxPolyCmd->texture;
    if (texId2 == GFX_TEXTURE_SCREEN) {
        sceGuTexFunc(GU_MODULATE, GU_RGBA);
    } else if (texId2 == GFX_TEXTURE_PRIM_FILTER) {
        sceGuTexFilter(GU_NEAREST, GU_NEAREST);
        sceGuTexFunc(GU_MODULATE, GU_RGBA);
    }
    if (texRef == 0) {
        sceGuEnable(GU_TEXTURE);
    }
    return 1;
}

int GfxCmd_RunScissor(GfxRectCmd *gfxRectCmd)
{
    sceGuScissor(gfxRectCmd->x0, gfxRectCmd->y0, gfxRectCmd->x1 - gfxRectCmd->x0, gfxRectCmd->y1 - gfxRectCmd->y0);
    return 1;
}

int GfxCmd_RunCircle(GfxCircleCmd *gfxCircleCmd)
{
    TexColorVertex *vertex = sceGuGetMemory((gfxCircleCmd->segments + 2) * sizeof(TexColorVertex));
    Addr texRef;
    float angleStep, theta;
    int i;
    TexColorVertex *p;
    vertex[0].color = gfxCircleCmd->centerColor;
    texRef = (Addr)Gfx_UseTexture(gfxCircleCmd->texture);
    Gfx_BindTexture((TexRef *)texRef, gfxCircleCmd->blend, gfxCircleCmd->texture);
    if (!texRef)
        sceGuDisable(GU_TEXTURE);
    vertex[0].x = gfxCircleCmd->centerX;
    vertex[0].y = gfxCircleCmd->centerY;
    vertex[0].z = 0.0f;
    theta = 0.0f;
    angleStep = 6.2831855f / (float)gfxCircleCmd->segments;
    for (i = 0; i < gfxCircleCmd->segments + 1; i++) {
        vertex[i + 1].x = cosf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleX;
        vertex[i + 1].y = sinf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleY;
        vertex[i + 1].z = 0.0f;
        vertex[i + 1].x += gfxCircleCmd->centerX;
        theta += angleStep;
        vertex[i + 1].y += gfxCircleCmd->centerY;
        vertex[i + 1].color = gfxCircleCmd->edgeColor;
    }
    sceGuDrawArray(GU_TRIANGLE_FAN, (void *)GU_VERTEX_TEXTURED_SCREEN, gfxCircleCmd->segments + 2, 0, vertex);
    if (!texRef)
        sceGuEnable(GU_TEXTURE);
    return 1;
}

struct RectOutlineCmd {
    char p[8];
    int x0, y0, x1, y1, blend;
    unsigned int lineColor;
};

int GfxCmd_RunRectOutline(void *cmdArg)
{
    RectOutlineCmd *cmd = (RectOutlineCmd *)cmdArg;
    struct ColorVertex *vertex = (ColorVertex *)sceGuGetMemory(0x50);
    unsigned int color;
    sceGuDisable(GU_TEXTURE);
    Gfx_BindTexture(0, cmd->blend, -1);
    vertex[0].x = cmd->x0;
    vertex[0].y = cmd->y0;
    vertex[1].x = cmd->x1;
    vertex[1].y = cmd->y0;
    vertex[2].x = cmd->x1;
    vertex[2].y = cmd->y1;
    vertex[3].x = cmd->x0;
    vertex[3].y = cmd->y1;
    vertex[4].x = cmd->x0;
    vertex[4].y = cmd->y0;
    color = cmd->lineColor;
    vertex[0].color = color;
    vertex[1].color = color;
    vertex[2].color = color;
    vertex[3].color = color;
    vertex[4].color = color;
    sceGuDrawArray(GU_LINE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_COLOR | GU_VERTEX_POS), 5, 0, vertex);
    sceGuEnable(GU_TEXTURE);
    return 1;
}

struct RunLineView {
    char p[8];
    float x0, y0, x1, y1;
    int blend;
    unsigned int color0;
    unsigned int color1;
};

int GfxCmd_RunLine(void *cmdArg)
{
    RunLineView *runLine = (RunLineView *)cmdArg;
    struct ColorVertex *vertex = (ColorVertex *)sceGuGetMemory(0x20);
    int r;
    sceGuDisable(GU_TEXTURE);
    Gfx_BindTexture(0, runLine->blend, -1);
    vertex[0].x = runLine->x0;
    vertex[0].y = runLine->y0;
    vertex[0].color = runLine->color0;
    vertex[1].x = runLine->x1;
    vertex[1].y = runLine->y1;
    vertex[1].color = runLine->color1;
    r = 1;
    sceGuDrawArray(GU_LINES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_COLOR | GU_VERTEX_POS), 2, 0, vertex);
    sceGuEnable(GU_TEXTURE);
    return r;
}

int GfxCmd_RunType9Stub(void)
{
    return 1;
}

int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd)
{
    Addr texRef = (Addr)Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture((TexRef *)texRef, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (!(texRef != 0)) {
        sceGuDisable(GU_TEXTURE);
    }
    if (!(gfxPolyCmd->texture != GFX_TEXTURE_SCREEN)) {
        sceGuTexFunc(GU_MODULATE, GU_RGB);
    }
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 0x3, 0,
        (const void *)AS_POINTER(*(int *)&gfxPolyCmd->vertices));
    if (!(gfxPolyCmd->texture != GFX_TEXTURE_SCREEN)) {
        sceGuTexFunc(GU_MODULATE, GU_RGBA);
    }
    if (!(texRef != 0)) {
        sceGuEnable(GU_TEXTURE);
    }
    return 0x1;
}

int GfxCmd_RunType12Stub(void)
{
    return 1;
}

typedef struct SpriteVertex {
    unsigned short u;
    unsigned short v;
    float x;
    float y;
    float z;
} SpriteVertex;

FORCE_INLINE void FlipSprite(SpriteVertex *vertex, int flip)
{
    switch (flip) {
    case GFX_FLIP_HORIZONTAL: {
        float u0 = vertex[0].u;
        float v0 = vertex[0].v;
        float u2;
        float v2;
        vertex[0].u = vertex[1].u;
        vertex[0].v = vertex[1].v;
        vertex[1].u = u0;
        vertex[1].v = v0;
        u2 = vertex[2].u;
        v2 = vertex[2].v;
        vertex[2].u = vertex[3].u;
        vertex[2].v = vertex[3].v;
        vertex[3].u = u2;
        vertex[3].v = v2;
        break;
    }
    case GFX_FLIP_VERTICAL: {
        float u0 = vertex[0].u;
        float v0 = vertex[0].v;
        float u1;
        float v1;
        vertex[0].u = vertex[2].u;
        vertex[0].v = vertex[2].v;
        vertex[2].u = u0;
        vertex[2].v = v0;
        u1 = vertex[1].u;
        v1 = vertex[1].v;
        vertex[1].u = vertex[3].u;
        vertex[1].v = vertex[3].v;
        vertex[3].u = u1;
        vertex[3].v = v1;
        break;
    }
    case GFX_FLIP_BOTH: {
        float u0 = vertex[0].u;
        float v0 = vertex[0].v;
        float u1;
        float v1;
        vertex[0].u = vertex[3].u;
        vertex[0].v = vertex[3].v;
        vertex[3].u = u0;
        vertex[3].v = v0;
        u1 = vertex[1].u;
        v1 = vertex[1].v;
        vertex[1].u = vertex[2].u;
        vertex[1].v = vertex[2].v;
        vertex[2].u = u1;
        vertex[2].v = v1;
        break;
    }
    }
}

FORCE_INLINE void MoveSprite(SpriteVertex *vertex, GfxSpriteCmd *gfxSpriteCmd)
{
    vertex[0].x += gfxSpriteCmd->centerX;
    vertex[0].y += gfxSpriteCmd->centerY;
    vertex[1].x += gfxSpriteCmd->centerX;
    vertex[1].y += gfxSpriteCmd->centerY;
    vertex[2].x += gfxSpriteCmd->centerX;
    vertex[2].y += gfxSpriteCmd->centerY;
    vertex[3].x += gfxSpriteCmd->centerX;
    vertex[3].y += gfxSpriteCmd->centerY;
}

FORCE_INLINE void SetCorners(SpriteVertex *vertex, float width, float height)
{
    vertex[0].x = -width;
    vertex[0].y = -height;
    vertex[0].z = 0.0f;
    vertex[1].x = width;
    vertex[1].y = -height;
    vertex[1].z = 0.0f;
    vertex[2].x = -width;
    vertex[2].y = height;
    vertex[2].z = 0.0f;
    vertex[3].x = width;
    vertex[3].y = height;
    vertex[3].z = 0.0f;
}

FORCE_INLINE void RotateSprite(SpriteVertex *vertex, GfxSpriteCmd *gfxSpriteCmd)
{
    Gfx_RotatePoint(&vertex[0].x, &vertex[0].y, gfxSpriteCmd->rotation);
    Gfx_RotatePoint(&vertex[1].x, &vertex[1].y, gfxSpriteCmd->rotation);
    Gfx_RotatePoint(&vertex[2].x, &vertex[2].y, gfxSpriteCmd->rotation);
    Gfx_RotatePoint(&vertex[3].x, &vertex[3].y, gfxSpriteCmd->rotation);
}

int GfxCmd_RunSprite(GfxSpriteCmd *gfxSpriteCmd)
{
    SpriteVertex *vertex = (SpriteVertex *)sceGuGetMemory(0x40);
    TexRef *tex = (TexRef *)Gfx_UseTexture(gfxSpriteCmd->texture);
    float width, height;
    if (!tex) {
        return 1;
    }
    Gfx_BindTexture(tex, gfxSpriteCmd->blend, gfxSpriteCmd->texture);
    width = (float)tex->halfWidth * gfxSpriteCmd->scaleX;
    height = (float)tex->halfHeight * gfxSpriteCmd->scaleY;
    SetCorners(vertex, width, height);
    if (gfxSpriteCmd->rotation != 0.0f) {
        RotateSprite(vertex, gfxSpriteCmd);
    }
    MoveSprite(vertex, gfxSpriteCmd);
    vertex[0].u = 0;
    vertex[0].v = 0;
    vertex[1].u = tex->width;
    vertex[1].v = 0;
    vertex[2].u = 0;
    vertex[2].v = tex->height;
    vertex[3].u = tex->width;
    vertex[3].v = tex->height;
    FlipSprite(vertex, gfxSpriteCmd->flip);
    sceGuColor(gfxSpriteCmd->color);
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS), 4, 0, vertex);
    return 1;
}

int GfxCmd_RunRing(GfxRingCmd *gfxRingCmd)
{
    int i;
    TexColorVertex *vertex;
    void *texRef;
    float angle, add;
    texRef = Gfx_UseTexture(gfxRingCmd->texture);
    if (!texRef)
        sceGuDisable(GU_TEXTURE);
    vertex = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * (gfxRingCmd->segments * 4 + 1));
    Gfx_BindTexture((TexRef *)texRef, gfxRingCmd->blend, gfxRingCmd->texture);
    angle = 0.0f;
    add = 6.2831855f / (float)gfxRingCmd->segments;
    for (i = 0; i < gfxRingCmd->segments * 4; i += 4) {
        vertex[i + 0].x = cosf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        vertex[i + 0].y = sinf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        vertex[i + 0].z = 0.0f;
        vertex[i + 0].x += gfxRingCmd->centerX;
        vertex[i + 0].y += gfxRingCmd->centerY;
        vertex[i + 0].color = gfxRingCmd->color2;
        vertex[i + 1].x = cosf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        vertex[i + 1].y = sinf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        vertex[i + 1].z = 0.0f;
        vertex[i + 1].x += gfxRingCmd->centerX;
        vertex[i + 1].y += gfxRingCmd->centerY;
        vertex[i + 1].color = gfxRingCmd->color2;
        vertex[i + 2].x = cosf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        vertex[i + 2].y = sinf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        vertex[i + 2].z = 0.0f;
        vertex[i + 2].x += gfxRingCmd->centerX;
        vertex[i + 2].y += gfxRingCmd->centerY;
        vertex[i + 2].color = gfxRingCmd->color;
        vertex[i + 3].x = cosf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        vertex[i + 3].y = sinf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        vertex[i + 3].z = 0.0f;
        vertex[i + 3].x += gfxRingCmd->centerX;
        vertex[i + 3].y += gfxRingCmd->centerY;
        vertex[i + 3].color = gfxRingCmd->color;
        angle += add;
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, &vertex[i]);
    }
    if (!texRef)
        sceGuEnable(GU_TEXTURE);
    return 1;
}

struct TileVertex {
    short u, v;
    float x, y, z;
};

typedef struct TileMap {
    int w, h;
    short count, size;
    int fC;
    REF(short) tiles;
} TileMap;

typedef struct GfxTiledImageCmd {
    char pad0[8];
    float offsetX, offsetY;
    int flip;
    int texture, blend;
    char pad1C[8];
    unsigned int color;
    Vec3 topLeft;
    char pad34[0xC];
    Vec3 topRight;
    char pad4C[0xC];
    Vec3 bottomLeft;
} GfxTiledImageCmd;

struct R2 {
    Vec2WA a, b;
};

inline void Normalize(Vec2WA &o, const Vec2WA &v)
{
    R2 r;
    Vfpu_Vec2Normalize(&r.a, &v);
    o = r.a;
}

#define NRM(t)                                                                                                         \
    Vec2WA t;                                                                                                          \
    Normalize(t, v);                                                                                                   \
    v = t;

FORCE_INLINE int TileBytes(int format, int tileSize)
{
    switch (format) {
    case GU_FORMAT_CLUT4:
        return (tileSize >> 1) * tileSize;
    case GU_FORMAT_CLUT8:
        return tileSize * tileSize;
    default:
        return tileSize * tileSize * 4;
    }
}

FORCE_INLINE void PlaceTile(TileVertex *verts, int n, int i1, int i2, int i3, float px, float py, float nx, float ux,
    float uy, float vx, float dy)
{
    verts[n].x = px;
    verts[n].y = py;
    verts[i1].x = nx;
    verts[i1].y = verts[n].y + uy;
    verts[i2].x = px + vx;
    verts[i2].y = verts[n].y + dy;
    verts[i3].x = verts[i1].x + vx;
    verts[i3].y = verts[i2].y + uy;
}

FORCE_INLINE void FlattenTile(TileVertex *verts, int n, int i1, int i2, int i3)
{
    verts[n].z = 0.0f;
    verts[i1].z = 0.0f;
    verts[i2].z = 0.0f;
    verts[i3].z = 0.0f;
}

int GfxCmd_RunTiledImage(GfxTiledImageCmd *cmd)
{
    Vec2 d;
    Vec2WA v;
    float sx;
    float sy;
    float fx;
    float fy;
    float mw;
    float mh;
    float ax;
    float ay;
    float ux;
    float uy;
    float vx;
    float dy;
    float y;
    int j;
    int n;
    TexRef *texRef = (TexRef *)Gfx_UseTexture(cmd->texture);
    if (!texRef)
        return 0;
    TileMap *map = (TileMap *)texRef->texture->image->palette;
    char *data = (char *)texRef->texture->image->data;
    TileVertex *verts = (TileVertex *)sceGuGetMemory(map->count * 64);
    int bytes;
    int tileSize = map->size;
    bytes = TileBytes(texRef->texture->image->format, tileSize);
    Gfx_BindTexture(texRef, cmd->blend, cmd->texture);
    d.x = cmd->topRight.x - cmd->topLeft.x;
    d.y = cmd->topRight.y - cmd->topLeft.y;
    sx = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)texRef->width;
    d.x = cmd->bottomLeft.x - cmd->topLeft.x;
    d.y = cmd->bottomLeft.y - cmd->topLeft.y;
    sy = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)texRef->height;
    fx = 1.0f - (float)(map->size * map->w - texRef->width) / (float)map->size;
    fy = 1.0f - (float)(map->size * map->h - texRef->height) / (float)map->size;
    mw = map->w;
    mh = map->h;
    v.x = cmd->topRight.x - cmd->topLeft.x;
    v.y = cmd->topRight.y - cmd->topLeft.y;
    NRM(t)
    ax = v.x * sx * map->size * mw;
    ay = v.y * sx * map->size * mw;
    v.x = cmd->bottomLeft.x - cmd->topLeft.x;
    v.y = cmd->bottomLeft.y - cmd->topLeft.y;
    NRM(t2)
    uy = ay / map->w;
    vx = v.x * sy * map->size * mh / map->h;
    dy = v.y * sy * map->size * mh / map->h;
    ux = ax / map->w;
    n = 0;
    sceGuTexFlush();
    sceGuTexMode(texRef->texture->image->format, 0, 0, texRef->texture->image->swizzled);
    sceGuColor(cmd->color);
    int flags = cmd->flip;
    if ((flags & GFX_FLIP_BOTH) == GFX_FLIP_BOTH) {
        y = cmd->topLeft.y - (uy - fx * uy) - (dy - dy * fy) + cmd->offsetY;
        int lastOff = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = cmd->topLeft.x + vx * j - (ux - fx * ux) - (vx - fy * vx) + cmd->offsetX;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    FlattenTile(verts, n, i1, i2, i3);
                    verts[i1].v = verts[n].v = verts[i2].u = verts[n].u = map->size;
                    verts[i3].v = verts[i2].v = verts[i3].u = verts[i1].u = 0;
                    PlaceTile(verts, n, i1, i2, i3, px, py, nx, ux, uy, vx, dy);
                    int tileOff = bytes * tile;
                    if (lastOff != tileOff) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + tileOff);
                        lastOff = tileOff;
                    }
                    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS), 4, 0,
                        &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else if (flags & GFX_FLIP_HORIZONTAL) {
        int lastOff = -1;
        y = cmd->topLeft.y - (uy - fx * uy) + cmd->offsetY;
        float xo = 0.0f;
        float ex = ux - fx * ux;
        float xz = cmd->topLeft.x + cmd->offsetX;
        int base = 0;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz - ex;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    FlattenTile(verts, n, i1, i2, i3);
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = map->size;
                    verts[n].v = verts[i1].v = verts[i3].u = verts[i1].u = 0;
                    PlaceTile(verts, n, i1, i2, i3, px, py, nx, ux, uy, vx, dy);
                    int tileOff = bytes * tile;
                    if (lastOff != tileOff) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + tileOff);
                        lastOff = tileOff;
                    }
                    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS), 4, 0,
                        &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
            xo += vx;
            base += map->w;
        }
    } else if (flags & GFX_FLIP_VERTICAL) {
        y = cmd->topLeft.y - (dy - dy * fy) + cmd->offsetY;
        int lastOff = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = cmd->topLeft.x + vx * j - (vx - fy * vx) + cmd->offsetX;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    FlattenTile(verts, n, i1, i2, i3);
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = 0;
                    verts[i3].u = verts[i1].u = verts[i1].v = verts[n].v = map->size;
                    PlaceTile(verts, n, i1, i2, i3, px, py, nx, ux, uy, vx, dy);
                    int tileOff = bytes * tile;
                    if (lastOff != tileOff) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + tileOff);
                        lastOff = tileOff;
                    }
                    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS), 4, 0,
                        &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else {
        y = cmd->topLeft.y + cmd->offsetY;
        float xz = cmd->topLeft.x + cmd->offsetX;
        int base = 0;
        int lastOff = -1;
        float xo = 0.0f;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz;
            int i = base;
            int end = i + map->w;
            for (; i < end; i++) {
                int tile = map->tiles[i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    FlattenTile(verts, n, i1, i2, i3);
                    verts[n].v = verts[i1].v = verts[i2].u = verts[n].u = 0;
                    verts[i1].u = verts[i3].u = verts[i2].v = verts[i3].v = map->size;
                    PlaceTile(verts, n, i1, i2, i3, px, py, nx, ux, uy, vx, dy);
                    int tileOff = bytes * tile;
                    if (lastOff != tileOff) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + tileOff);
                        lastOff = tileOff;
                    }
                    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS), 4, 0,
                        &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
            xo += vx;
            base += map->w;
        }
    }
    return 1;
}

void GfxCmd_ResetLists(void)
{
    int i, j;
    for (i = 0; i < g_GfxLayerCount; i++) {
        for (j = 0; j < g_GfxPriorityCount; j++) {
            g_GfxBackLists[i].heads[j].next = 0;
            g_GfxBackLists[i].tails[j] = &g_GfxBackLists[i].heads[j];
            g_GfxLists[i].heads[j].next = 0;
            g_GfxLists[i].tails[j] = &g_GfxLists[i].heads[j];
        }
    }
    g_GfxCmdBufferUsed = 0;
}
