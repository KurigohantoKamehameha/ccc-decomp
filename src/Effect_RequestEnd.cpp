#include "game/effect.h"
#include "game/effect_funcs.h"

void Effect_RequestEnd(Effect *s)
{
    s->tag = 1;
}
