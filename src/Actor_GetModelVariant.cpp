#include "game/actor.h"
struct S { char pad[0xA9C]; int v; };
extern "C" int Actor_GetModelVariant(Actor *s)
{
    return s->modelVariant;
}
