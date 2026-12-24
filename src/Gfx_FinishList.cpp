#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
void Gfx_FinishList(void)
{
    sceGuFinish();
    sceGuSync(0, 0);
}
}
