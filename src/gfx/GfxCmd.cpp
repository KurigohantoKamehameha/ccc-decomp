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
#include "game/vec.h"
#include "game/vfpu_funcs.h"

typedef struct Sub18 {
    int flags;
    char pad04[0x14];
} Sub18;

typedef struct Obj08 {
    int id;
    int count;
    Sub18 *textures;
} Obj08;

int GfxCmd_Init(int a0, int a1, int a2)
{
    int i;
    Obj08 *o;
    if (g_GfxCmdBuffer != 0) {
        return 0;
    }
    g_GfxCmdBuffer = (char *)Mem_NewArray(a0);
    memset(g_GfxCmdBuffer, 0, a0);
    g_GfxCmdBufferSize = a0;
    g_GfxLayerCount = a1;
    g_GfxPriorityCount = a2;
    g_GfxCmdBufferUsed = 0;
    g_GfxLists = (GfxCmdList *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxLists[i].heads = (GfxCmd *)Mem_NewArray(a2 * 8);
        g_GfxLists[i].tails = (GfxCmd **)Mem_NewArray(a2 * 4);
        memset(g_GfxLists[i].heads, 0, a2 * 8);
        memset(g_GfxLists[i].tails, 0, a2 * 4);
    }
    g_GfxBackLists = (GfxCmdList *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxBackLists[i].heads = (GfxCmd *)Mem_NewArray(a2 * 8);
        g_GfxBackLists[i].tails = (GfxCmd **)Mem_NewArray(a2 * 4);
        memset(g_GfxBackLists[i].heads, 0, a2 * 8);
        memset(g_GfxBackLists[i].tails, 0, a2 * 4);
    }
    for (i = 0; i < 0x400; i++) {
        g_TexBankSlots[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        g_TexBankEntries[i].id = -1;
        g_TexBankEntries[i].textures = (void *)0;
    }
    PrimFilter_InitBuffer();
    o = (Obj08 *)TexBank_New(1, 4);
    o->textures[0].flags = 2;
    o->textures[1].flags = 2;
    o->textures[2].flags = 2;
    o->textures[3].flags = 0x20;
    return 1;
}

void *GfxCmd_New(int size)
{
    char *p;
    size = (size + 3) & ~3;
    if (g_GfxCmdBufferUsed + size >= g_GfxCmdBufferSize)
        return 0;
    p = g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    g_GfxCmdBufferUsed += size;
    return p;
}

int GfxCmd_Push(GfxCmd *gfxCmd, int layer, int pri)
{
    if (pri < 0) {
        int i = abs(pri);
        g_GfxBackLists[layer].tails[i]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxBackLists[layer].tails[i] = gfxCmd;
    } else {
        g_GfxLists[layer].tails[pri]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxLists[layer].tails[pri] = gfxCmd;
    }
    return 1;
}

typedef struct Node {
    int type;
    struct Node *next;
} Node;

typedef struct Slot {
    int pad;
    Node *head;
} Slot;

typedef struct Bank {
    Slot *slots;
    int pad;
} Bank;

extern "C" {
extern void (*g_GfxCmdHandlers[])(Node *);
}

void GfxCmd_RunLayer(int idx, int alt)
{
    Bank *b;
    Node *n;
    int i;
    b = (Bank *)(alt ? g_GfxBackLists : g_GfxLists);
    for (i = 0; i < g_GfxPriorityCount; i++) {
        for (n = b[idx].slots[i].head; n; n = n->next) {
            g_GfxCmdHandlers[n->type](n);
        }
    }
}

int GfxCmd_PushSprite(int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxSpriteCmd *cmd = (GfxSpriteCmd *)GfxCmd_New(0x2C);
    if (!cmd)
        return 0;
    GfxCmd_Push((GfxCmd *)cmd, layer, pri);
    cmd->type = 1;
    cmd->centerX = x0;
    cmd->centerY = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->rotation = x2;
    cmd->blend = b;
    cmd->flip = c;
    cmd->texture = d;
    cmd->color = a;
    return 1;
}

static inline void ClampI(int *v, int lo, int hi)
{
    *v = *v < lo ? lo : (*v > hi ? hi : *v);
}

struct GfxBounds {
    int x0, y0, x1, y1;
};

int GfxCmd_PushScissor(Rect *rect, int layer, int pri, float dx, float dy)
{
    GfxRectCmd *cmd = (GfxRectCmd *)GfxCmd_New(0x18);
    if (cmd) {
        GfxCmd_Push((GfxCmd *)cmd, layer, pri);
        cmd->type = 3;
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

int GfxCmd_PushCallback(int v, int layer, int pri)
{
    GfxCmd *c = (GfxCmd *)GfxCmd_New(0xC);
    if (!c)
        return 0;
    GfxCmd_Push(c, layer, pri);
    c->type = 0xD;
    c->value = v;
    return 1;
}

struct CB {
    int a, b;
    void (*fn)(void);
};

int GfxCmd_RunCallback(void *cArg)
{
    CB *c = (CB *)cArg;
    c->fn();
    return 1;
}

int GfxCmd_PushRecolor(int v, int layer, int pri)
{
    GfxCmd *c = (GfxCmd *)GfxCmd_New(0xC);
    if (!c)
        return 0;
    GfxCmd_Push(c, layer, pri);
    c->type = 0xE;
    c->value = v;
    return 1;
}

int GfxCmd_RunRecolor(GfxCmd *gfxCmd)
{
    (*(int *)&g_RecolorColor) = gfxCmd->value;
    return 1;
}

void GfxCmd_BeginState(void)
{
    sceGuDisable(3);
    sceGuDisable(1);
    sceGuDepthMask(1);
    sceGuDisable(6);
    sceGuDisable(5);
    sceGuTexFilter(0, 0);
    sceGuTexFunc(0, 1);
    sceGuShadeModel(1);
    sceGuTexWrap(1, 1);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuEnable(4);
    sceGuSetStatus(0x15, 0);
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
    int s = (int)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 1);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)s);
}

void GfxCmd_FlushFront(void)
{
    int i;
    int s;
    PrimFilter_Capture();
    s = (int)sceGuGetAllStatus();
    GfxCmd_BeginState();
    for (i = 0; i < g_GfxLayerCount; i++)
        GfxCmd_RunLayer(i, 0);
    GfxCmd_FlushStub();
    sceGuSetAllStatus((void *)s);
}

int GfxCmd_RunPoly(GfxPolyCmd *gfxPolyCmd)
{
    int temp_a0;
    int temp_a0_2;
    int temp_v0;

    temp_v0 = (int)Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture((TexRef *)temp_v0, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (temp_v0 == 0) {
        sceGuDisable(9);
    }
    temp_a0 = gfxPolyCmd->texture;
    if (temp_a0 == 0x10000) {
        sceGuTexFunc(0, 0);
    } else if (temp_a0 == 0x10003) {
        sceGuTexFilter(1, 1);
        sceGuTexFunc(0, 0);
    }
    sceGuDrawArray(4, (void *)0x80019F, 4, 0, gfxPolyCmd->vertices);
    temp_a0_2 = gfxPolyCmd->texture;
    if (temp_a0_2 == 0x10000) {
        sceGuTexFunc(0, 1);
    } else if (temp_a0_2 == 0x10003) {
        sceGuTexFilter(0, 0);
        sceGuTexFunc(0, 1);
    }
    if (temp_v0 == 0) {
        sceGuEnable(9);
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
    TexColorVertex *v = sceGuGetMemory((gfxCircleCmd->segments + 2) * sizeof(TexColorVertex));
    int t;
    float da, theta;
    int i;
    TexColorVertex *p;
    v[0].color = gfxCircleCmd->centerColor;
    t = (int)Gfx_UseTexture(gfxCircleCmd->texture);
    Gfx_BindTexture((TexRef *)t, gfxCircleCmd->blend, gfxCircleCmd->texture);
    if (!t)
        sceGuDisable(9);
    v[0].x = gfxCircleCmd->centerX;
    v[0].y = gfxCircleCmd->centerY;
    v[0].z = 0.0f;
    theta = 0.0f;
    da = 6.2831855f / (float)gfxCircleCmd->segments;
    for (i = 0; i < gfxCircleCmd->segments + 1; i++) {
        v[i + 1].x = cosf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleX;
        v[i + 1].y = sinf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleY;
        v[i + 1].z = 0.0f;
        v[i + 1].x += gfxCircleCmd->centerX;
        theta += da;
        v[i + 1].y += gfxCircleCmd->centerY;
        v[i + 1].color = gfxCircleCmd->edgeColor;
    }
    sceGuDrawArray(5, (void *)0x80019F, gfxCircleCmd->segments + 2, 0, v);
    if (!t)
        sceGuEnable(9);
    return 1;
}

struct O {
    char p[8];
    int x0, y0, x1, y1, blend;
    unsigned int lineColor;
};

int GfxCmd_RunRectOutline(void *oArg)
{
    O *o = (O *)oArg;
    struct ColorVertex *v = (ColorVertex *)sceGuGetMemory(0x50);
    unsigned int c;
    sceGuDisable(9);
    Gfx_BindTexture(0, o->blend, -1);
    v[0].x = o->x0;
    v[0].y = o->y0;
    v[1].x = o->x1;
    v[1].y = o->y0;
    v[2].x = o->x1;
    v[2].y = o->y1;
    v[3].x = o->x0;
    v[3].y = o->y1;
    v[4].x = o->x0;
    v[4].y = o->y0;
    c = o->lineColor;
    v[0].color = c;
    v[1].color = c;
    v[2].color = c;
    v[3].color = c;
    v[4].color = c;
    sceGuDrawArray(2, (void *)0x80019C, 5, 0, v);
    sceGuEnable(9);
    return 1;
}

struct RunLineView {
    char p[8];
    float x0, y0, x1, y1;
    int blend;
    unsigned int color0;
    unsigned int color1;
};

int GfxCmd_RunLine(void *oArg)
{
    RunLineView *o = (RunLineView *)oArg;
    struct ColorVertex *v = (ColorVertex *)sceGuGetMemory(0x20);
    int r;
    sceGuDisable(9);
    Gfx_BindTexture(0, o->blend, -1);
    v[0].x = o->x0;
    v[0].y = o->y0;
    v[0].color = o->color0;
    v[1].x = o->x1;
    v[1].y = o->y1;
    v[1].color = o->color1;
    r = 1;
    sceGuDrawArray(1, (void *)0x80019C, 2, 0, v);
    sceGuEnable(9);
    return r;
}

int GfxCmd_RunType9Stub(void)
{
    return 1;
}

int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd)
{
    int r0 = (int)Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture((TexRef *)r0, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (!(r0 != 0)) {
        sceGuDisable(0x9);
    }
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0);
    }
    sceGuDrawArray(0x4, (void *)(0x80019F), 0x3, 0, (const void *)(*(int *)&gfxPolyCmd->vertices));
    if (!(gfxPolyCmd->texture != 0x10000)) {
        sceGuTexFunc(0, 0x1);
    }
    if (!(r0 != 0)) {
        sceGuEnable(0x9);
    }
    return 0x1;
}

int GfxCmd_RunType12Stub(void)
{
    return 1;
}

typedef struct Vtx {
    unsigned short u;
    unsigned short v;
    float x;
    float y;
    float z;
} Vtx;

int GfxCmd_RunSprite(GfxSpriteCmd *gfxSpriteCmd)
{
    Vtx *v = (Vtx *)sceGuGetMemory(0x40);
    TexRef *tex = (TexRef *)Gfx_UseTexture(gfxSpriteCmd->texture);
    float w, h;
    if (!tex) {
        return 1;
    }
    Gfx_BindTexture(tex, gfxSpriteCmd->blend, gfxSpriteCmd->texture);
    w = (float)tex->halfWidth * gfxSpriteCmd->scaleX;
    h = (float)tex->halfHeight * gfxSpriteCmd->scaleY;
    v[0].x = -w;
    v[0].y = -h;
    v[0].z = 0.0f;
    v[1].x = w;
    v[1].y = -h;
    v[1].z = 0.0f;
    v[2].x = -w;
    v[2].y = h;
    v[2].z = 0.0f;
    v[3].x = w;
    v[3].y = h;
    v[3].z = 0.0f;
    if (gfxSpriteCmd->rotation != 0.0f) {
        Gfx_RotatePoint(&v[0].x, &v[0].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[1].x, &v[1].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[2].x, &v[2].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[3].x, &v[3].y, gfxSpriteCmd->rotation);
    }
    v[0].x += gfxSpriteCmd->centerX;
    v[0].y += gfxSpriteCmd->centerY;
    v[1].x += gfxSpriteCmd->centerX;
    v[1].y += gfxSpriteCmd->centerY;
    v[2].x += gfxSpriteCmd->centerX;
    v[2].y += gfxSpriteCmd->centerY;
    v[3].x += gfxSpriteCmd->centerX;
    v[3].y += gfxSpriteCmd->centerY;
    v[0].u = 0;
    v[0].v = 0;
    v[1].u = tex->width;
    v[1].v = 0;
    v[2].u = 0;
    v[2].v = tex->height;
    v[3].u = tex->width;
    v[3].v = tex->height;
    switch (gfxSpriteCmd->flip) {
    case 1: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u2;
        float v2;
        v[0].u = v[1].u;
        v[0].v = v[1].v;
        v[1].u = u0;
        v[1].v = v0;
        u2 = v[2].u;
        v2 = v[2].v;
        v[2].u = v[3].u;
        v[2].v = v[3].v;
        v[3].u = u2;
        v[3].v = v2;
        break;
    }
    case 2: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[2].u;
        v[0].v = v[2].v;
        v[2].u = u0;
        v[2].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[3].u;
        v[1].v = v[3].v;
        v[3].u = u1;
        v[3].v = v1;
        break;
    }
    case 3: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[3].u;
        v[0].v = v[3].v;
        v[3].u = u0;
        v[3].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[2].u;
        v[1].v = v[2].v;
        v[2].u = u1;
        v[2].v = v1;
        break;
    }
    }
    sceGuColor(gfxSpriteCmd->color);
    sceGuDrawArray(4, (void *)0x800182, 4, 0, v);
    return 1;
}

int GfxCmd_RunRing(GfxRingCmd *gfxRingCmd)
{
    int i;
    TexColorVertex *b;
    void *k;
    float angle, add;
    k = Gfx_UseTexture(gfxRingCmd->texture);
    if (!k)
        sceGuDisable(9);
    b = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * (gfxRingCmd->segments * 4 + 1));
    Gfx_BindTexture((TexRef *)k, gfxRingCmd->blend, gfxRingCmd->texture);
    angle = 0.0f;
    add = 6.2831855f / (float)gfxRingCmd->segments;
    for (i = 0; i < gfxRingCmd->segments * 4; i += 4) {
        b[i + 0].x = cosf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        b[i + 0].y = sinf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        b[i + 0].z = 0.0f;
        b[i + 0].x += gfxRingCmd->centerX;
        b[i + 0].y += gfxRingCmd->centerY;
        b[i + 0].color = gfxRingCmd->color2;
        b[i + 1].x = cosf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        b[i + 1].y = sinf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        b[i + 1].z = 0.0f;
        b[i + 1].x += gfxRingCmd->centerX;
        b[i + 1].y += gfxRingCmd->centerY;
        b[i + 1].color = gfxRingCmd->color2;
        b[i + 2].x = cosf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        b[i + 2].y = sinf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        b[i + 2].z = 0.0f;
        b[i + 2].x += gfxRingCmd->centerX;
        b[i + 2].y += gfxRingCmd->centerY;
        b[i + 2].color = gfxRingCmd->color;
        b[i + 3].x = cosf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        b[i + 3].y = sinf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        b[i + 3].z = 0.0f;
        b[i + 3].x += gfxRingCmd->centerX;
        b[i + 3].y += gfxRingCmd->centerY;
        b[i + 3].color = gfxRingCmd->color;
        angle += add;
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, &b[i]);
    }
    if (!k)
        sceGuEnable(9);
    return 1;
}

struct RunTiledImageVtx {
    short u, v;
    float x, y, z;
};

struct Map {
    int w, h;
    short count, size;
    int fC;
    short *tiles;
};

struct Tex {
    unsigned short fmt, order;
    int f4, f8, fC;
    char *data;
    int f14;
    Map *map;
};

struct Res {
    int f0, f4;
    Tex *tex;
};

struct Layer {
    char pad0[8];
    float ox, oy;
    int flags;
    int id, pal;
    char pad1C[8];
    unsigned int color;
    Vec3 a;
    char pad34[0xC];
    Vec3 b;
    char pad4C[0xC];
    Vec3 c;
};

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

int GfxCmd_RunTiledImage(Layer *s)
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
    TexRef *spr = (TexRef *)Gfx_UseTexture(s->id);
    if (!spr)
        return 0;
    Map *map = ((Res *)spr->texture)->tex->map;
    char *data = ((Res *)spr->texture)->tex->data;
    RunTiledImageVtx *verts = (RunTiledImageVtx *)sceGuGetMemory(map->count * 64);
    int bytes;
    int sz = map->size;
    switch (((Res *)spr->texture)->tex->fmt) {
    case 4:
        bytes = (sz >> 1) * sz;
        break;
    case 5:
        bytes = sz * sz;
        break;
    default:
        bytes = sz * sz * 4;
        break;
    }
    Gfx_BindTexture(spr, s->pal, s->id);
    d.x = s->b.x - s->a.x;
    d.y = s->b.y - s->a.y;
    sx = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->width;
    d.x = s->c.x - s->a.x;
    d.y = s->c.y - s->a.y;
    sy = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->height;
    fx = 1.0f - (float)(map->size * map->w - spr->width) / (float)map->size;
    fy = 1.0f - (float)(map->size * map->h - spr->height) / (float)map->size;
    mw = map->w;
    mh = map->h;
    v.x = s->b.x - s->a.x;
    v.y = s->b.y - s->a.y;
    NRM(t)
    ax = v.x * sx * map->size * mw;
    ay = v.y * sx * map->size * mw;
    v.x = s->c.x - s->a.x;
    v.y = s->c.y - s->a.y;
    NRM(t2)
    uy = ay / map->w;
    vx = v.x * sy * map->size * mh / map->h;
    dy = v.y * sy * map->size * mh / map->h;
    ux = ax / map->w;
    n = 0;
    sceGuTexFlush();
    sceGuTexMode(((Res *)spr->texture)->tex->fmt, 0, 0, ((Res *)spr->texture)->tex->order);
    sceGuColor(s->color);
    int flags = s->flags;
    if ((flags & 3) == 3) {
        y = s->a.y - (uy - fx * uy) - (dy - dy * fy) + s->oy;
        int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (ux - fx * ux) - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i1].v = verts[n].v = verts[i2].u = verts[n].u = map->size;
                    verts[i3].v = verts[i2].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, (void *)0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else if (flags & 1) {
        int last = -1;
        y = s->a.y - (uy - fx * uy) + s->oy;
        float xo = 0.0f;
        float ex = ux - fx * ux;
        float xz = s->a.x + s->ox;
        int base = 0;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz - ex;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = map->size;
                    verts[n].v = verts[i1].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, (void *)0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
            xo += vx;
            base += map->w;
        }
    } else if (flags & 2) {
        y = s->a.y - (dy - dy * fy) + s->oy;
        int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = 0;
                    verts[i3].u = verts[i1].u = verts[i1].v = verts[n].v = map->size;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, (void *)0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else {
        y = s->a.y + s->oy;
        float xz = s->a.x + s->ox;
        int base = 0;
        int last = -1;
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
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[n].v = verts[i1].v = verts[i2].u = verts[n].u = 0;
                    verts[i1].u = verts[i3].u = verts[i2].v = verts[i3].v = map->size;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, (void *)0x800182, 4, 0, &verts[n]);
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
