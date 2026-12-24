#include "game/gfx_vertex.h"
#include "game/gfx_funcs.h"

extern "C" {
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
}
