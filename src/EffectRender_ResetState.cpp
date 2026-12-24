#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"

void EffectRender_ResetState(void)
{
    D_08AEFE70 = -1;
    (*(int *)&D_08AEFE74) = -1;
}
