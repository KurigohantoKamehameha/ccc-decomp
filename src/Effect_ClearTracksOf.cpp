#include "game/effect_funcs.h"

void Effect_ClearTracksOf(EffectView *effectView)
{
    Effect_FreeTracks((Effect *)effectView);
}
