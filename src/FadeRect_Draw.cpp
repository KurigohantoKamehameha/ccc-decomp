#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

struct Vertex {
    float u, v;
    unsigned int color;
    float x, y, z;
};

struct Quad {
    Vertex v[4];
};

struct Rect {
    float left, top, right, bottom;
    unsigned int color;
    char pad14[0xC];
    unsigned int flags;
    int layer;
    int priority;
};

extern Quad g_FadeRectQuad;
extern void *memcpy(void *, const void *, unsigned int);

void FadeRect_Draw(Rect *r)
{
    if (r->flags & 3) {
        Vertex v[4];
        memcpy(v, &g_FadeRectQuad, sizeof(v));
        v[0].x = r->left;
        v[0].y = r->bottom;
        v[1].x = r->right;
        v[1].y = r->bottom;
        v[2].x = r->left;
        v[2].y = r->top;
        v[3].x = r->right;
        v[3].y = r->top;
        for (int i = 0; i < 4; i++) v[i].color = r->color;
        Gfx_DrawPoly(v, 0, 0, -1, r->layer, r->priority, 0.0f, 0.0f);
    }
}

}
