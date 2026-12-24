#include "game/scroll_bar.h"

extern "C" {
typedef struct Vertex
{
    int f0, f4, color;
    float x, y, z;
} Vertex;

extern Vertex g_ScrollBarQuad[4];
extern void *memcpy(void *, const void *, unsigned int);
extern void Gfx_DrawPoly(Vertex *, void *, void *, int, int, int, float, float);

void ScrollBar_DrawRect(ScrollBar *bar, int color, float x, float y, float dx, float dy)
{
    float base = x;
    Vertex vertices[4];
    float left = base;
    float right = dx + base;
    float top = y;
    int tint = color;
    ScrollBar *state = bar;
    float bottom = dy + y;
    memcpy(vertices, g_ScrollBarQuad, sizeof(vertices));
    vertices[0].color = tint;
    vertices[0].x = left;
    vertices[0].y = bottom;
    vertices[1].color = tint;
    vertices[1].x = right;
    vertices[1].y = bottom;
    vertices[2].color = tint;
    vertices[2].x = left;
    vertices[2].y = top;
    vertices[3].color = tint;
    vertices[3].x = right;
    void *texture = (void *)state->current.drawMode;
    vertices[3].y = top;
    Gfx_DrawPoly(vertices, texture, 0, -1, state->current.layer, state->current.priority, 0.0f, 0.0f);
}
}
