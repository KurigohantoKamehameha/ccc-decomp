#include "game/effect_screen_funcs.h"

int EffectScreen_UseDrawBuffer(void)
{
    int r0 = EffectScreen_SetDrawTexture(0x200, 0x200, 0x200);
    return r0;
}
