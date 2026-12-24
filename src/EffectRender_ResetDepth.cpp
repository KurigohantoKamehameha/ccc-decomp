#include "game/effect_render_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char D_08AF08B8[];
extern "C" int D_08AF08B0;

int EffectRender_ResetDepth(void)
{
    int r0 = (int)sceVfpuMemset((unsigned char *)(&D_08AF08B8), -1, 0x4);
    D_08AF08B0 = 0;
    return r0;
}
