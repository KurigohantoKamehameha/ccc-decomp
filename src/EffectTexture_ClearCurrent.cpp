#include "game/effect_texture_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char D_08AF0C9C[];

int EffectTexture_ClearCurrent(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = (int)sceVfpuMemset((unsigned char *)(&D_08AF0C9C), 0, 0xC);
    return r0;
}
