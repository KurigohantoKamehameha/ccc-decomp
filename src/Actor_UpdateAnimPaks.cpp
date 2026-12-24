#include "game/actor.h"

extern "C" void CharaAnimPaks_UpdateStub(CharaAnimPaks *);

extern "C" void Actor_UpdateAnimPaks(Actor *actor)
{
    CharaAnimPaks_UpdateStub(&actor->animPaks);
}
