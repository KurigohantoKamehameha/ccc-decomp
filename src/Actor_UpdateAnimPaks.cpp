#include "game/actor.h"

extern "C" void CharaAnimPaks_UpdateStub(void*);
extern "C" void Actor_UpdateAnimPaks(Actor *s)
{
    CharaAnimPaks_UpdateStub(s->animPaks);
}
