#include "game/effect_funcs.h"

void Effect_ClearTracksOf(EffectView *effectView, int b, int c, int d)
{
    Effect_FreeTracks((Effect *)effectView);
}
