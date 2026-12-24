#include "game/effect_render_funcs.h"

extern "C" int D_08AEFE70;
extern "C" int D_08AEFE74;

void EffectRender_ResetState(void)
{
    D_08AEFE70 = -1;
    D_08AEFE74 = -1;
}
