#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" int D_08A2973C, D_08A29740, D_08A29744;

void Gfx_SetClearValues(int a, int b, int c)
{
    sceGuClearColor(a);
    D_08A2973C = a;
    sceGuClearDepth(b);
    D_08A29740 = b;
    sceGuClearStencil(c);
    D_08A29744 = c;
}
