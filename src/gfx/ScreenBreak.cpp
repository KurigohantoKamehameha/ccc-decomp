#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
#include "game/screen_break.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_work.h"
#include "game/frame_globals.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/screen_break_globals.h"
#include "game/screen_fx_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"
#include "game/vram.h"
#ifdef CCC_PORT
#include "wide.h"

extern "C" {
#include "../psp/hardware.h"
}

// A picture of another shape has more tiles, up to one four times as wide as high.
#define MAX_TILES 336

typedef struct Tiles {
    ScreenBreakQuad quads[MAX_TILES];
    Mat44A matrices[MAX_TILES];
    Vec3 position[MAX_TILES], velocity[MAX_TILES], rotation[MAX_TILES], spin[MAX_TILES], scale[MAX_TILES];
    unsigned char alpha[MAX_TILES], red[MAX_TILES], green[MAX_TILES], blue[MAX_TILES], delay[MAX_TILES];
} Tiles;

static Tiles s_Tiles;
static int s_TileCount, s_MoreColumns, s_MoreRows;

static int CountMore(int margin)
{
    return (margin + 23) / 48;
}

static void FitTiles(void)
{
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    s_MoreColumns = CountMore(marginX);
    s_MoreRows = CountMore(marginY);
    s_TileCount = (6 + 2 * s_MoreRows) * (21 + 4 * s_MoreColumns);
}

#define TILES (&s_Tiles)
#define TILE_COUNT s_TileCount
#define TILE_ROWS (6 + 2 * s_MoreRows)
#define TILE_COLUMNS(count) ((count) + 2 * s_MoreColumns)
#define TILE_LEFT(x) ((x) - 48.0f * s_MoreColumns)
#define TILE_TOP (-48.0f * s_MoreRows)
#else
#define TILES g_ScreenBreak.work
#define TILE_COUNT 0x7E
#define TILE_ROWS 6
#define TILE_COLUMNS(count) (count)
#define TILE_LEFT(x) (x)
#define TILE_TOP 0.0f
#endif

void ScreenBreak_FadeOut(void)
{
    if ((g_ScreenBreak.flags & SCREEN_BREAK_ACTIVE) == 0) {
        return;
    }
    g_ScreenBreak.flags = (g_ScreenBreak.flags | SCREEN_BREAK_FADING);
}

int ScreenBreak_IsDone(void)
{
    return ((unsigned int)(g_ScreenBreak.flags & SCREEN_BREAK_DONE) >> 4);
}

void ScreenBreak_UpdateMatrices(void)
{
    if (!(g_ScreenBreak.kind > 0)) {
        if (!(g_ScreenBreak.kind < 0)) {
            ScreenBreak_BuildQuadMatrices(g_ScreenBreak.kind);
            return;
        }
        return;
    }
    if (!((g_ScreenBreak.kind < 2) == 0)) {
        ScreenBreak_BuildShardMatrices((g_ScreenBreak.kind < 2));
        return;
    }
}

void ScreenBreak_Update(void)
{
    ScreenBreak *screenBreak = &g_ScreenBreak;
    signed char flags = screenBreak->flags;
    if (!(flags & SCREEN_BREAK_ACTIVE) || !g_ScreenBreak.work)
        return;
    screenBreak->frame++;
    screenBreak->totalFrames++;
    if (screenBreak->duration < screenBreak->frame || (flags & SCREEN_BREAK_DONE)) {
        ScreenFx_Stop();
        return;
    }
    if (screenBreak->holdFrames < screenBreak->frame) {
        screenBreak->flags = flags | SCREEN_BREAK_MOVING;
        if (!(screenBreak->flags & SCREEN_BREAK_FADING))
            screenBreak->frame--;
    }
    switch (screenBreak->kind) {
    case SCREEN_BREAK_QUADS:
        ScreenBreak_UpdateQuads();
        break;
    case SCREEN_BREAK_SHARDS:
        ScreenBreak_UpdateShards();
        break;
    }
    ScreenBreak_UpdateMatrices();
}

void ScreenBreak_Draw(void)
{
    if (!(g_ScreenBreak.kind > 0)) {
        if (!(g_ScreenBreak.kind < 0)) {
            ScreenBreak_DrawQuads(g_ScreenBreak.kind);
            return;
        }
        return;
    }
    if (!((g_ScreenBreak.kind < 2) == 0)) {
        ScreenBreak_DrawShards((g_ScreenBreak.kind < 2));
        return;
    }
}

void ScreenBreak_UpdateQuads(void)
{
    int i;
    int n;
    int alpha;
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_FADING)) {
        g_ScreenBreak.noiseAlpha = Random_Next() & 0xFF;
    } else {
        n = 20 - g_ScreenBreak.frame;
        if (n < 1)
            n = 1;
        alpha = g_ScreenBreak.noiseAlpha - g_ScreenBreak.noiseAlpha / n;
        if (alpha < 0)
            alpha = 0;
        g_ScreenBreak.noiseAlpha = alpha;
    }
    for (i = 0; i < TILE_COUNT; i++) {
        if (TILES->delay[i] < g_ScreenBreak.totalFrames / 2) {
            TILES->red[i] -= 0x20;
            TILES->green[i] -= 0x20;
            TILES->blue[i] -= 0x20;
        }
        if (g_ScreenBreak.holdFrames < g_ScreenBreak.frame) {
            // Original bug: divides by 0 in the last frame. The PSP allows that, a PC does not.
            alpha = TILES->alpha[i] - TILES->alpha[i] / (g_ScreenBreak.duration - g_ScreenBreak.frame);
            if (alpha < 0)
                alpha = 0;
            TILES->alpha[i] = alpha;
            Vfpu_Vec3Add(&TILES->rotation[i], &TILES->rotation[i], &TILES->spin[i]);
            Vfpu_Vec3Add(&TILES->position[i], &TILES->position[i], &TILES->velocity[i]);
        }
    }
}

typedef struct Snap {
    int work;

    union {
        signed char flags;

        struct {
            BITS6(signed char, busy : 1, ready : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 3);
        };
    };

    char p5[3];
    REF(void) data;
    char pC[2];
    signed char frame, kind, totalFrames;
} Snap;

typedef struct Vtx {
    short u, v, x, y, z;
} Vtx;

static inline void Put(Vtx *vertex, int u, int v, int x, int y, int z)
{
    vertex->u = u;
    vertex->v = v;
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static inline void Step(int kind)
{
    switch (kind) {
    case SCREEN_BREAK_QUADS:
        ScreenBreak_InitQuads();
        break;
    case SCREEN_BREAK_SHARDS:
        ScreenBreak_InitShards();
        break;
    }
}

void ScreenBreak_Start(int kind)
{
    Snap *snap = (Snap *)&g_ScreenBreak;
    if ((snap->flags & SCREEN_BREAK_ACTIVE) || !g_EffectWorkBuffer.buffer)
        return;
    ScreenFx_Stop();
    Random_Seed(0);
    if (!g_ScreenBreak.work)
        return;
    Step(kind);
    snap->kind = kind;
    {
        void *tex = EffectScreen_GetDrawBuffer();
        char *vram = (char *)sceGeEdramGetAddr();
        Addr savedStatus = (Addr)sceGuGetAllStatus();
        Vtx *vertex;
        sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)VRAM_WORK, 0x100);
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
        sceGuTexImage(0, 0x200, 0x200, 0x200, tex);
        vertex = (Vtx *)sceGuGetMemory(0xA0);
        Put(&vertex[0], 0, 0, 0, 0, 0);
        Put(&vertex[1], 60, 272, 32, 128, 0);
        Put(&vertex[2], 60, 0, 32, 0, 0);
        Put(&vertex[3], 120, 272, 64, 128, 0);
        Put(&vertex[4], 120, 0, 64, 0, 0);
        Put(&vertex[5], 180, 272, 96, 128, 0);
        Put(&vertex[6], 180, 0, 96, 0, 0);
        Put(&vertex[7], 240, 272, 128, 128, 0);
        Put(&vertex[8], 240, 0, 128, 0, 0);
        Put(&vertex[9], 300, 272, 160, 128, 0);
        Put(&vertex[10], 300, 0, 160, 0, 0);
        // Original typo: 196 should be 192.
        Put(&vertex[11], 360, 272, 196, 128, 0);
        Put(&vertex[12], 360, 0, 192, 0, 0);
        Put(&vertex[13], 420, 272, 224, 128, 0);
        Put(&vertex[14], 420, 0, 224, 0, 0);
        Put(&vertex[15], 480, 272, 256, 128, 0);
        sceGuEnable(GU_TEXTURE);
        sceGuColor(-1);
        sceGuDrawArrayN(GU_SPRITES, (void *)(GU_VERTEX_SCREEN | GU_VERTEX_UV16 | GU_VERTEX_POS16), 2, 8, 0, vertex);
        sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)AS_POINTER(g_FrameIndex & 1 ? VRAM_FRAME1 : 0), 0x200);
        sceGuScissor(0, 0, 480, 272);
        snap->data = g_EffectWorkBuffer.buffer;
        sceGuCopyImage(
            GU_FORMAT_5551, 0, 0, 0x100, 0x80, 0x100, (void *)((UAddr)vram + VRAM_WORK), 0, 0, 0x100, snap->data);
        sceGuTexSync();
        sceGuTexFlush();
        sceGuSetAllStatus((void *)savedStatus);
        snap->busy = 1;
        snap->b4 = 0;
        snap->ready = 1;
        snap->frame = 0;
        snap->totalFrames = 0;
    }
}

typedef struct Corner {
    Vec3 v[4];
} Corner;

extern "C" {
extern Corner g_BreakQuadCorners;
}

static inline float ScreenU(float x)
{
    float r = 1.0f / 480.0f;
    r *= x;
    return r;
}

static inline float ScreenV(float x)
{
    float r = 1.0f / 272.0f;
    r *= x;
    return r;
}

#define NEXT_A                                                                                                         \
    TILES->delay[n] = Random_Next() & 7;                                                                               \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define NEXT_B                                                                                                         \
    TILES->delay[n++] = Random_Next() & 7;                                                                             \
    pos.x += 48.0f;
#define INIT_QUAD(X)                                                                                                   \
    {                                                                                                                  \
        Vfpu_Vec3Add((Vec3 *)&TILES->quads[n].v[0].x, &pos, &c.v[0]);                                                  \
        Vfpu_Vec3Add((Vec3 *)&TILES->quads[n].v[1].x, &pos, &c.v[1]);                                                  \
        Vfpu_Vec3Add((Vec3 *)&TILES->quads[n].v[2].x, &pos, &c.v[2]);                                                  \
        Vfpu_Vec3Add((Vec3 *)&TILES->quads[n].v[3].x, &pos, &c.v[3]);                                                  \
        TILES->quads[n].v[0].u = ScreenU(TILES->quads[n].v[0].x);                                                      \
        TILES->quads[n].v[0].v = ScreenV(TILES->quads[n].v[0].y);                                                      \
        TILES->quads[n].v[1].u = ScreenU(TILES->quads[n].v[1].x);                                                      \
        TILES->quads[n].v[1].v = ScreenV(TILES->quads[n].v[1].y);                                                      \
        TILES->quads[n].v[2].u = ScreenU(TILES->quads[n].v[2].x);                                                      \
        TILES->quads[n].v[2].v = ScreenV(TILES->quads[n].v[2].y);                                                      \
        TILES->quads[n].v[3].u = ScreenU(TILES->quads[n].v[3].x);                                                      \
        TILES->quads[n].v[3].v = ScreenV(TILES->quads[n].v[3].y);                                                      \
        TILES->quads[n].v[0].color = TILES->quads[n].v[1].color = TILES->quads[n].v[2].color =                         \
            TILES->quads[n].v[3].color = -1;                                                                           \
        TILES->alpha[n] = TILES->red[n] = TILES->green[n] = TILES->blue[n] = 255;                                      \
        Vfpu_Vec3Copy(&TILES->position[n], &pos);                                                                      \
        Vfpu_Vec3Sub(&TILES->velocity[n], &TILES->position[n], &center);                                               \
        Vfpu_Vec3Normalize(&TILES->velocity[n], &TILES->velocity[n]);                                                  \
        Vfpu_Vec3Scale(&TILES->velocity[n], &TILES->velocity[n], 5.0f);                                                \
        TILES->rotation[n].x = 0.0f;                                                                                   \
        TILES->rotation[n].y = 0.0f;                                                                                   \
        TILES->rotation[n].z = 0.0f;                                                                                   \
        TILES->spin[n].x = Random_FloatSigned() * 0.15f * 2.0f;                                                        \
        TILES->spin[n].y = Random_FloatSigned() * 0.15f * 2.0f;                                                        \
        TILES->spin[n].z = Random_FloatSigned() * 0.15f * 2.0f;                                                        \
        TILES->scale[n].x = 1.0f;                                                                                      \
        TILES->scale[n].y = 1.0f;                                                                                      \
        TILES->scale[n].z = 1.0f;                                                                                      \
        Vfpu_Mat4Identity(&TILES->matrices[n]);                                                                        \
        Vfpu_Vec4Set(&t, pos.x, pos.y, pos.z, 0.0f);                                                                   \
        Vfpu_Mat4Translate(&TILES->matrices[n], &TILES->matrices[n], &t);                                              \
        X                                                                                                              \
    }

void ScreenBreak_InitQuads(void)
{
    Corner c;
    Vec3 pos, center;
    Vec4A t;
    int row, col, n;
#ifdef CCC_PORT
    FitTiles();
#endif
    memcpy(&c, &g_BreakQuadCorners, sizeof(c));
    pos.x = 0.0f;
    pos.y = TILE_TOP;
    pos.z = 0.0f;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    n = 0;
    for (row = 0; row < TILE_ROWS; row++) {
        pos.x = TILE_LEFT(24.0f);
        for (col = 0; col < TILE_COLUMNS(10); col++)
            INIT_QUAD(NEXT_A)
        pos.y += 24.0f;
        pos.x = TILE_LEFT(0.0f);
        for (col = 0; col < TILE_COLUMNS(11); col++)
            INIT_QUAD(NEXT_B)
        pos.y += 24.0f;
    }
    g_ScreenBreak.holdFrames = 0;
    g_ScreenBreak.duration = 30;
    g_ScreenBreak.noiseAlpha = 255;
}

void ScreenBreak_DrawQuads(int arg0)
{
    unsigned int rgb = 0x00FFFF00;
    Addr savedStatus;
    struct Mat44A m0, m1, m2;
    struct Vec3WA at, eye, up;
    struct Mat44A m3, m4;
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_ACTIVE) || !(g_ScreenBreak.flags & SCREEN_BREAK_READY) ||
        !g_ScreenBreak.work)
        return;
#ifdef CCC_PORT
    Label_Place(LABEL_WHOLE);
#endif
    savedStatus = (Addr)sceGuGetAllStatus();
    sceGuSetAllStatus(0);
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    at.w = 0;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 50.0f;
    eye.w = 0;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    up.w = 0;
    Vfpu_Mat4Identity(&m0);
    sceGuSetMatrix(GU_MATRIX_TEXTURE, &m0);
    Vfpu_Mat4Identity(&m0);
    sceVfpuOrthoMatrix(&m0, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &m0);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &m1);
    Vfpu_Mat4Identity(&m2);
    sceGuSetMatrix(GU_MATRIX_WORLD, &m2);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuTexImage(0, 0x100, 0x80, 0x100, g_ScreenBreak.texture);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(GU_TEXTURE);
    sceKernelDcacheWritebackRange(TILES->quads, TILE_COUNT * sizeof(ScreenBreakQuad));
    sceGuDrawArrayN(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, 4, TILE_COUNT, 0, TILES->quads);
    sceGuDisable(GU_TEXTURE);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    sceGuBlendFunc(GU_ADD, GU_DOUBLE_SRC_ALPHA, GU_FIXED, 0, -1);
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_FADING)) {
        struct ColorVertex *vertex = (struct ColorVertex *)sceGuGetMemory(TILE_COUNT * 5 * sizeof(struct ColorVertex));
        int count = 0;
        int i;
        struct ColorVertex *p;
        int vertIndex = 0;
        for (i = 0; i < TILE_COUNT; i++) {
            vertex[vertIndex].x = TILES->quads[i].v[0].x;
            vertex[vertIndex].y = TILES->quads[i].v[0].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)TILES->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = TILES->quads[i].v[1].x;
            vertex[vertIndex].y = TILES->quads[i].v[1].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)TILES->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = TILES->quads[i].v[3].x;
            vertex[vertIndex].y = TILES->quads[i].v[3].y;
            vertex[vertIndex].color = ((unsigned int)TILES->alpha[i] << 24) | rgb;
            vertex[vertIndex].z = 0.0f;
            vertIndex++;
            vertex[vertIndex].x = TILES->quads[i].v[2].x;
            vertex[vertIndex].y = TILES->quads[i].v[2].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)TILES->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = TILES->quads[i].v[0].x;
            vertex[vertIndex].y = TILES->quads[i].v[0].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)TILES->alpha[i] << 24) | rgb;
            vertIndex++;
            count++;
        }
        sceGuDrawArrayN(GU_LINE_STRIP, (void *)(GU_VERTEX_COLOR | GU_VERTEX_POS), 5, count, 0, vertex);
    }
    EffectCamera_GetProjection((Mat4 *)&m3);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &m3);
    sceGuSetMatrix(GU_MATRIX_VIEW, EffectCamera_GetView(&m4));
    sceGuSetAllStatus((void *)savedStatus);
#ifdef CCC_PORT
    Label_Place(LABEL_MIDDLE);
#endif
}

typedef struct InitShardsCorner {
    Vec3 v[6];
} InitShardsCorner;

extern "C" {
extern InitShardsCorner g_BreakShardCorners;
}

static inline unsigned char Mod(unsigned int a, unsigned char m)
{
    return a & m;
}

#define Rand7() Mod(Random_Next(), 7)
#define PUTD(l, v)                                                                                                     \
    {                                                                                                                  \
        bool neg = Random_Float01() < 0.5f;                                                                            \
        l = (v) < 0.0f ? -spd : spd;                                                                                   \
    }
#define SET_UV(i)                                                                                                      \
    g_ScreenBreak.work->shards[n].v[i].u = scaleU * g_ScreenBreak.work->shards[n].v[i].x;                              \
    g_ScreenBreak.work->shards[n].v[i].v = scaleV * g_ScreenBreak.work->shards[n].v[i].y;
#define InitShardsNEXT_A                                                                                               \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define InitShardsNEXT_B                                                                                               \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define INIT_HEX(X)                                                                                                    \
    {                                                                                                                  \
        Vec3 d;                                                                                                        \
        unsigned char r;                                                                                               \
        Vfpu_Vec3Copy((Vec3 *)&g_ScreenBreak.work->shards[n].v[0].x, &pos);                                            \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[1].x, &pos, &c.v[0]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[2].x, &pos, &c.v[1]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[3].x, &pos, &c.v[2]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[4].x, &pos, &c.v[3]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[5].x, &pos, &c.v[4]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[6].x, &pos, &c.v[5]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[7].x, &pos, &c.v[0]);                                    \
        SET_UV(0)                                                                                                      \
        SET_UV(1)                                                                                                      \
        SET_UV(2)                                                                                                      \
        SET_UV(3)                                                                                                      \
        SET_UV(4)                                                                                                      \
        SET_UV(5)                                                                                                      \
        SET_UV(6)                                                                                                      \
        SET_UV(7)                                                                                                      \
        g_ScreenBreak.work->shards[n].v[0].color = g_ScreenBreak.work->shards[n].v[1].color =                          \
            g_ScreenBreak.work->shards[n].v[2].color = g_ScreenBreak.work->shards[n].v[3].color =                      \
                g_ScreenBreak.work->shards[n].v[4].color = g_ScreenBreak.work->shards[n].v[5].color =                  \
                    g_ScreenBreak.work->shards[n].v[6].color = g_ScreenBreak.work->shards[n].v[7].color = -1;          \
        g_ScreenBreak.work->alpha[n] = g_ScreenBreak.work->red[n] = g_ScreenBreak.work->green[n] =                     \
            g_ScreenBreak.work->blue[n] = 255;                                                                         \
        do {                                                                                                           \
            r = Rand7();                                                                                               \
        } while (count[r] >= 15);                                                                                      \
        g_ScreenBreak.work->delay[n] = r;                                                                              \
        count[r]++;                                                                                                    \
        Vfpu_Vec3Sub(&d, (Vec3 *)&g_ScreenBreak.work->shards[n].v[0].x, &center);                                      \
        if (g_ScreenBreak.work->delay[n] & 1) {                                                                        \
            PUTD(g_ScreenBreak.work->velocity[n].x, d.x)                                                               \
            g_ScreenBreak.work->velocity[n].y = 0.0f;                                                                  \
            g_ScreenBreak.work->velocity[n].z = 0.0f;                                                                  \
        } else {                                                                                                       \
            PUTD(g_ScreenBreak.work->velocity[n].y, d.y)                                                               \
            g_ScreenBreak.work->velocity[n].x = 0.0f;                                                                  \
            g_ScreenBreak.work->velocity[n].z = 0.0f;                                                                  \
        }                                                                                                              \
        g_ScreenBreak.work->rotation[n].x = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].y = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].z = 0.0f;                                                                      \
        g_ScreenBreak.work->spin[n].x = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->spin[n].y = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->spin[n].z = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->scale[n].x = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].y = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].z = 1.0f;                                                                         \
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[n]);                                                           \
        Vfpu_Vec4Set(&t, pos.x, pos.y, pos.z, 0.0f);                                                                   \
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[n], &g_ScreenBreak.work->matrices[n], &t);                    \
        X                                                                                                              \
    }

void ScreenBreak_InitShards(void)
{
    float spd = 2.0f;
    int count[8] = {0};
    InitShardsCorner c;
    Vec3 pos, center;
    Vec4A t;
    float scaleU, scaleV;
    int row, i, n, j;
    memcpy(&c, &g_BreakShardCorners, sizeof(c));
    pos.x = 0.0f;
    pos.z = 0.0f;
    center.x = 240.0f;
    center.z = 0.0f;
    center.y = 136.0f;
    n = 0;
    scaleU = 1.0f / 480.0f;
    scaleV = 1.0f / 272.0f;
    pos.y = -8.0f;
    for (row = 0; row < 5; row++) {
        pos.x = 0.0f;
        for (i = 0; i < 10; i++)
            INIT_HEX(InitShardsNEXT_A)
        pos.x = 24.0f;
        pos.y += 32.0f;
        for (j = 0; j < 11; j++)
            INIT_HEX(InitShardsNEXT_B)
        pos.y += 32.0f;
    }
    g_ScreenBreak.holdFrames = 0;
    g_ScreenBreak.duration = 30;
    g_ScreenBreak.noiseAlpha = 255;
}

void ScreenBreak_UpdateShards(void)
{
    int i;
    int n;
    int alpha;
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_FADING)) {
        g_ScreenBreak.noiseAlpha = Random_Next() & 0xFF;
    } else {
        n = 20 - g_ScreenBreak.frame;
        if (n < 1)
            n = 1;
        alpha = g_ScreenBreak.noiseAlpha - g_ScreenBreak.noiseAlpha / n;
        if (alpha < 0)
            alpha = 0;
        g_ScreenBreak.noiseAlpha = alpha;
    }
    for (i = 0; i < 105; i++) {
        if (g_ScreenBreak.work->delay[i] < g_ScreenBreak.totalFrames / 2) {
            g_ScreenBreak.work->red[i] -= 0x10;
            if (g_ScreenBreak.work->red[i] < 0x20)
                g_ScreenBreak.work->red[i] = 0xFF;
            g_ScreenBreak.work->green[i] -= 0x10;
            if (g_ScreenBreak.work->green[i] < 0x20)
                g_ScreenBreak.work->green[i] = 0xFF;
            g_ScreenBreak.work->blue[i] -= 0x10;
            if (g_ScreenBreak.work->blue[i] < 0x20)
                g_ScreenBreak.work->blue[i] = 0xFF;
        }
        if (g_ScreenBreak.work->delay[i] < g_ScreenBreak.frame / 2 && g_ScreenBreak.holdFrames < g_ScreenBreak.frame) {
            // Original bug: divides by 0 in the last frame, like ScreenBreak_UpdateQuads.
            alpha = g_ScreenBreak.work->alpha[i] -
                    g_ScreenBreak.work->alpha[i] / (g_ScreenBreak.duration - g_ScreenBreak.frame);
            if (alpha < 0)
                alpha = 0;
            g_ScreenBreak.work->alpha[i] = alpha;
            Vfpu_Vec3Add(
                &g_ScreenBreak.work->velocity[i], &g_ScreenBreak.work->velocity[i], &g_ScreenBreak.work->velocity[i]);
            Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[i].v[0].x, (Vec3 *)&g_ScreenBreak.work->shards[i].v[0].x,
                &g_ScreenBreak.work->velocity[i]);
        }
    }
}

void ScreenBreak_DrawShards(int arg0)
{
    unsigned int rgb = 0x00FFFF00;
    Addr savedStatus;
    struct Mat44A m0, m1, m2;
    struct Vec3WA at, eye, up;
    struct Mat44A m3, m4;
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_ACTIVE) || !(g_ScreenBreak.flags & SCREEN_BREAK_READY) ||
        !g_ScreenBreak.work)
        return;
    savedStatus = (Addr)sceGuGetAllStatus();
    sceGuSetAllStatus(0);
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    at.w = 0;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 50.0f;
    eye.w = 0;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    up.w = 0;
    Vfpu_Mat4Identity(&m0);
    sceGuSetMatrix(GU_MATRIX_TEXTURE, &m0);
    Vfpu_Mat4Identity(&m0);
    sceVfpuOrthoMatrix(&m0, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &m0);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &m1);
    Vfpu_Mat4Identity(&m2);
    sceGuSetMatrix(GU_MATRIX_WORLD, &m2);
    sceGuEnable(GU_BLEND);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuTexImage(0, 0x100, 0x80, 0x100, g_ScreenBreak.texture);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(GU_TEXTURE);
    sceKernelDcacheWritebackRange(g_ScreenBreak.work->shards, 0x4EC0);
    sceGuDrawArrayN(GU_TRIANGLE_FAN, (void *)GU_VERTEX_TEXTURED, 8, 0x69, 0, g_ScreenBreak.work->shards);
    sceGuDisable(GU_TEXTURE);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    sceGuBlendFunc(GU_ADD, GU_DOUBLE_SRC_ALPHA, GU_FIXED, 0, -1);
    if (!(g_ScreenBreak.flags & SCREEN_BREAK_FADING)) {
        struct ColorVertex *vertex = (struct ColorVertex *)sceGuGetMemory(0x2DF0);
        int count = 0;
        int i;
        int vertIndex = 0;
        for (i = 0; i < 0x69; i++) {
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[1].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[1].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[2].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[2].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[3].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[3].y;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertex[vertIndex].z = 0.0f;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[4].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[4].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[5].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[5].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[6].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[6].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            vertex[vertIndex].x = g_ScreenBreak.work->shards[i].v[7].x;
            vertex[vertIndex].y = g_ScreenBreak.work->shards[i].v[7].y;
            vertex[vertIndex].z = 0.0f;
            vertex[vertIndex].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            vertIndex++;
            count++;
        }
        sceGuDrawArrayN(GU_LINE_STRIP, (void *)(GU_VERTEX_COLOR | GU_VERTEX_POS), 7, count, 0, vertex);
    }
    EffectCamera_GetProjection((Mat4 *)&m3);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &m3);
    sceGuSetMatrix(GU_MATRIX_VIEW, EffectCamera_GetView(&m4));
    EffectScreen_DrawNoise(g_ScreenBreak.noiseAlpha);
    sceGuSetAllStatus((void *)savedStatus);
}

extern Vec3 g_BreakQuadPoints[4];

void ScreenBreak_BuildQuadMatrices(int arg0)
{
    Vec4A center;
    Vec3 points[4];
    Mat44A matrix;
    int i = 0;
    memcpy(points, g_BreakQuadPoints, sizeof(points));
    for (; i < TILE_COUNT; i++) {
        Vfpu_Mat4Identity(&TILES->matrices[i]);
        TILES->quads[i].v[0].color = TILES->quads[i].v[1].color = TILES->quads[i].v[2].color =
            TILES->quads[i].v[3].color = (TILES->alpha[i] & 0xFF) << 24 | (TILES->blue[i] & 0xFF) << 16 |
                                         (TILES->green[i] & 0xFF) << 8 | (TILES->red[i] & 0xFF);
        Mat4_ScaleRow0((Mat4 *)&TILES->matrices[i], (Vec4A *)&TILES->matrices[i], TILES->scale[i].x);
        Mat4_ScaleRow1((Mat4 *)&TILES->matrices[i], &TILES->matrices[i], TILES->scale[i].y);
        Mat4_ScaleRow2((Mat4 *)&TILES->matrices[i], &TILES->matrices[i], TILES->scale[i].z);
        Mat4_RotateYXZ((Mat4 *)&TILES->matrices[i], (Mat4 *)&TILES->matrices[i], TILES->rotation[i].x,
            TILES->rotation[i].y, TILES->rotation[i].z);
        Vfpu_Vec4Set(&center, TILES->position[i].x, TILES->position[i].y, TILES->position[i].z, 0.0f);
        Vfpu_Mat4Translate(&TILES->matrices[i], &TILES->matrices[i], &center);
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[0].x;
        matrix.m[3][1] = points[0].y;
        matrix.m[3][2] = points[0].z;
        Vfpu_Mat4Mul(&matrix, &TILES->matrices[i], &matrix);
        TILES->quads[i].v[0].x = matrix.m[3][0];
        TILES->quads[i].v[0].y = matrix.m[3][1];
        TILES->quads[i].v[0].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[1].x;
        matrix.m[3][1] = points[1].y;
        matrix.m[3][2] = points[1].z;
        Vfpu_Mat4Mul(&matrix, &TILES->matrices[i], &matrix);
        TILES->quads[i].v[1].x = matrix.m[3][0];
        TILES->quads[i].v[1].y = matrix.m[3][1];
        TILES->quads[i].v[1].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[2].x;
        matrix.m[3][1] = points[2].y;
        matrix.m[3][2] = points[2].z;
        Vfpu_Mat4Mul(&matrix, &TILES->matrices[i], &matrix);
        TILES->quads[i].v[2].x = matrix.m[3][0];
        TILES->quads[i].v[2].y = matrix.m[3][1];
        TILES->quads[i].v[2].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[3].x;
        matrix.m[3][1] = points[3].y;
        matrix.m[3][2] = points[3].z;
        Vfpu_Mat4Mul(&matrix, &TILES->matrices[i], &matrix);
        TILES->quads[i].v[3].x = matrix.m[3][0];
        TILES->quads[i].v[3].y = matrix.m[3][1];
        TILES->quads[i].v[3].z = matrix.m[3][2];
    }
}

extern Vec3 g_BreakShardPoints[6];

void ScreenBreak_BuildShardMatrices(int arg0)
{
    Vec4A center;
    Vec3 points[6];
    Mat44A matrix;
    int i = 0;
    memcpy(points, g_BreakShardPoints, sizeof(points));
    for (; i < 0x69; i++) {
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[i]);
        g_ScreenBreak.work->shards[i].v[0].color = g_ScreenBreak.work->shards[i].v[1].color =
            g_ScreenBreak.work->shards[i].v[2].color = g_ScreenBreak.work->shards[i].v[3].color =
                g_ScreenBreak.work->shards[i].v[4].color = g_ScreenBreak.work->shards[i].v[5].color =
                    g_ScreenBreak.work->shards[i].v[6].color = g_ScreenBreak.work->shards[i].v[7].color =
                        (g_ScreenBreak.work->alpha[i] & 0xFF) << 24 | (g_ScreenBreak.work->blue[i] & 0xFF) << 16 |
                        (g_ScreenBreak.work->green[i] & 0xFF) << 8 | (g_ScreenBreak.work->red[i] & 0xFF);
        Mat4_ScaleRow0((Mat4 *)&g_ScreenBreak.work->matrices[i], (Vec4A *)&g_ScreenBreak.work->matrices[i],
            g_ScreenBreak.work->scale[i].x);
        Mat4_ScaleRow1(
            (Mat4 *)&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].y);
        Mat4_ScaleRow2(
            (Mat4 *)&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].z);
        Mat4_RotateYXZ((Mat4 *)&g_ScreenBreak.work->matrices[i], (Mat4 *)&g_ScreenBreak.work->matrices[i],
            g_ScreenBreak.work->rotation[i].x, g_ScreenBreak.work->rotation[i].y, g_ScreenBreak.work->rotation[i].z);
        Vfpu_Vec4Set(&center, g_ScreenBreak.work->shards[i].v[0].x, g_ScreenBreak.work->shards[i].v[0].y,
            g_ScreenBreak.work->shards[i].v[0].z, 0.0f);
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], &center);
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[0].x;
        matrix.m[3][1] = points[0].y;
        matrix.m[3][2] = points[0].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[1].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[1].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[1].z = matrix.m[3][2];
        g_ScreenBreak.work->shards[i].v[7].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[7].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[7].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[1].x;
        matrix.m[3][1] = points[1].y;
        matrix.m[3][2] = points[1].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[2].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[2].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[2].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[2].x;
        matrix.m[3][1] = points[2].y;
        matrix.m[3][2] = points[2].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[3].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[3].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[3].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[3].x;
        matrix.m[3][1] = points[3].y;
        matrix.m[3][2] = points[3].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[4].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[4].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[4].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[4].x;
        matrix.m[3][1] = points[4].y;
        matrix.m[3][2] = points[4].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[5].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[5].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[5].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[5].x;
        matrix.m[3][1] = points[5].y;
        matrix.m[3][2] = points[5].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[6].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[6].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[6].z = matrix.m[3][2];
    }
}
