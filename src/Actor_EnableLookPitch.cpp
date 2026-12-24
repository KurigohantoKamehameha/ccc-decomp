#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_EnableLookPitch(Actor *actor)
{
    LookAt_EnablePitch(&actor->motion);
}
