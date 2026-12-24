#include "game/actor_funcs.h"
#include "game/chara_anim_paks_funcs.h"

void Actor_UpdateAnimPaks(Actor *actor)
{
    CharaAnimPaks_UpdateStub(&actor->animPaks);
}
