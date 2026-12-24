#include "game/effect.h"

extern "C" void Effect_RequestEnd(Effect *s)
{
    s->tag = 1;
}
