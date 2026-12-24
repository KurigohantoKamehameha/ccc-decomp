#include "game/effect_screen_funcs.h"

int EffectScreen_UseShownBuffer(void)
{
    int r0 = EffectScreen_SetShownTexture(0x200, 0x200, 0x200);
    return r0;
}
