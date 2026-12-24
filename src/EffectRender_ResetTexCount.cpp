#include "game/effect_render_funcs.h"

extern "C" unsigned char g_EffectTexCount;

void EffectRender_ResetTexCount(void)
{
    g_EffectTexCount = 0xFF;
}
