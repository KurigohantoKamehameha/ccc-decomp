#include "game/funcs.h"
#include "game/protos.h"
#include "game/panel_surface.h"

struct Vertex {
    float u, v;
    int color;
    float x, y;
    char pad14[4];
};

static inline bool HasFlag(int flags, int mask)
{
    return (flags & mask) != 0;
}

extern "C" int Gfx_DrawTiledImage(void *, int, int, int, int, int, float, float);

extern "C" void func_088B9680(Surface *s)
{
    if (HasFlag(s->f34, 16)) return;
    struct {
        char pad00[8];
        Vertex vertices[4];
    } quad;
    int mode = 0;
    if (HasFlag(s->f34, 32)) mode = 256;
    int flip = 0;
    if (HasFlag(s->f34, 4)) flip |= 1;
    if (HasFlag(s->f34, 8)) flip |= 2;
    float x = s->f0;
    float y = s->f4;
    int width = 0, height = 0;
    if (s->enabled == 1) {
        width = s->f3C;
        height = s->f40;
    }
    quad.vertices[0].x = x;
    quad.vertices[0].y = y;
    quad.vertices[1].x = x + width;
    quad.vertices[1].y = y;
    quad.vertices[2].x = x;
    quad.vertices[2].y = y + height;
    quad.vertices[3].x = x + width;
    quad.vertices[3].y = y + height;
    quad.vertices[0].color = s->color;
    quad.vertices[1].color = s->color;
    quad.vertices[2].color = s->color;
    quad.vertices[3].color = s->color;
    quad.vertices[0].u = 0;
    quad.vertices[0].v = 0;
    quad.vertices[1].u = width;
    quad.vertices[1].v = 0;
    quad.vertices[2].u = 0;
    quad.vertices[2].v = height;
    quad.vertices[3].u = width;
    quad.vertices[3].v = height;
    if (HasFlag(s->f34, 2))
        Gfx_DrawPoly(quad.vertices, mode, flip, s->f2C, s->pad24, s->layer, 0, 0);
    else if (s->f34 & 1)
        Gfx_DrawTiledImage(quad.vertices, mode, flip, s->f2C, s->pad24, s->layer, 0, 0);
}
