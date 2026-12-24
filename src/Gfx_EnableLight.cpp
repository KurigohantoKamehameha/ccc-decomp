#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

void Gfx_EnableLight(unsigned char n, unsigned char on)
{
    int s = 0xB;
    if (n == 1)
        s = 0xC;
    else if (n == 2)
        s = 0xD;
    else if (n == 3)
        s = 0xE;
    if (on)
        sceGuEnable(s);
    else
        sceGuDisable(s);
}
