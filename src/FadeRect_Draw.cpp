#include "game/funcs.h"
#include "game/protos.h"
#include "game/fade_rect.h"
extern "C" {

struct Vertex {
    float u, v;
    unsigned int color;
    float x, y, z;
};

struct Quad {
    Vertex v[4];
};



extern Quad g_FadeRectQuad;
extern void *memcpy(void *, const void *, unsigned int);

void FadeRect_Draw(FadeRect *rect)
{
    if (rect->flags & 3) {
        Vertex v[4];
        memcpy(v, &g_FadeRectQuad, sizeof(v));
        v[0].x = rect->left;
        v[0].y = rect->bottom;
        v[1].x = rect->right;
        v[1].y = rect->bottom;
        v[2].x = rect->left;
        v[2].y = rect->top;
        v[3].x = rect->right;
        v[3].y = rect->top;
        for (int i = 0; i < 4; i++) v[i].color = rect->color;
        Gfx_DrawPoly(v, 0, 0, -1, rect->layer, rect->priority, 0.0f, 0.0f);
    }
}

}
