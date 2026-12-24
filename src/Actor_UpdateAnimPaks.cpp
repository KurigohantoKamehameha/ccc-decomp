#include "game/actor_funcs.h"

extern "C" void CharaAnimPaks_UpdateStub(CharaAnimPaks *);

void Actor_UpdateAnimPaks(Actor *actor)
{
    CharaAnimPaks_UpdateStub(&actor->animPaks);
}
