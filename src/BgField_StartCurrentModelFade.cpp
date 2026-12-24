#include "game/bg_field_funcs.h"

extern "C" {
void BgField_StartCurrentModelFade(int a, int b, float x, float y)
{
    void *bg = (void *)BgField_Get();
    if (bg)
        BgField_StartModelFade((BgField *)bg, a, b, x, y);
}
}
