#include "game/effect_texture_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char D_08AF0C9C[];

void EffectTexture_ClearCurrent(void)
{
    (int)sceVfpuMemset((unsigned char *)(&D_08AF0C9C), 0, 0xC);
}
