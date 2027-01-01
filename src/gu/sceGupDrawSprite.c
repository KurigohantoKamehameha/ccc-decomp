#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx { REF(unsigned int) start; REF(unsigned int) stall; REF(unsigned int) current; int fC; int f10; int matrices[32]; int f94; int f98; int pixelFormat; int fA0; int fA4; int scissorEnable; int left; int top; int right; int bottom; int spriteU; int spriteV; int spriteX; int spriteY; int clearColor; int clearStencil; int clearDepth; int nearPlane; int farPlane; int depthOffset; int fragment2x; int tfx; int tcc; int proj; int mapmode; int fF8; } GuCtx;
struct SpriteVertex { short u, v, x, y, z; };
static inline void sendCommandi(GuCtx *gu, int cmd, Addr argument) { *(gu->current++) = (cmd << 24) | argument; }

static inline void *reserve(GuCtx *gu, int size)
{
    unsigned int *start = gu->current;
    unsigned int *end = (unsigned int *)((UAddr)start + ((size + 3) & ~3) + 8);
    UAddr high = (0x10 << 24) | (((UAddr)end >> 24) & 0xF) << 16;
    UAddr low = (8 << 24) | ((UAddr)end & 0xFFFFFF);
    start[0] = high;
    start[1] = low;
    gu->current = end;
    return start + 2;
}

static inline void drawArray(GuCtx *gu, int prim, int type, int count, const void *vertices)
{
    if (type)
        sendCommandi(gu, 0x12, type);
    if (vertices) {
        sendCommandi(gu, 0x10, (((UAddr)vertices >> 24) & 0xF) << 16);
        sendCommandi(gu, 1, (UAddr)vertices & 0xFFFFFF);
    }
    sendCommandi(gu, 4, (prim << 16) | count);
}

void sceGupDrawSprite(GuCtx *gu, int x, int y, int z, int u, int v, int flip, int rotate)
{
    int width = gu->spriteU, height = gu->spriteV, sizeX = gu->spriteX, sizeY = gu->spriteY;
    struct SpriteVertex *vertices = (struct SpriteVertex *)reserve(gu, sizeof(struct SpriteVertex) * 2);
    int flipU = flip & 1, flipV = (flip >> 1) & 1;
    vertices[0].u = u;
    vertices[0].v = v;
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[1].u = u + width;
    vertices[1].v = v + height;
    vertices[1].x = x + sizeX;
    vertices[1].y = y + sizeY;
    vertices[1].z = z;
    if (flipU) {
        {
            short swap = vertices[0].u;
            vertices[0].u = vertices[1].u;
            vertices[1].u = swap;
        }
    }
    if (flipV) {
        {
            short swap = vertices[0].v;
            vertices[0].v = vertices[1].v;
            vertices[1].v = swap;
        }
    }
    switch (rotate) {
    case 0:
        break;
    case 1:
        {
            short swap = vertices[0].y;
            vertices[0].y = vertices[1].y;
            vertices[1].y = swap;
        }
        break;
    case 2:
        {
            short swapX = vertices[0].x, swapY = vertices[0].y;
            vertices[0].x = vertices[1].x;
            vertices[0].y = vertices[1].y;
            vertices[1].x = swapX;
            vertices[1].y = swapY;
        }
        break;
    case 3:
        {
            short swap = vertices[0].x;
            vertices[0].x = vertices[1].x;
            vertices[1].x = swap;
        }
        break;
    }
    drawArray(gu, 6, 0x800102, 2, vertices);
}
