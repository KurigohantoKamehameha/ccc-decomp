#include "game/actor_funcs.h"

extern "C" void LookAt_EnablePitch(void *);

void Actor_EnableLookPitch(Actor *actor)
{
    LookAt_EnablePitch(&actor->motion);
}
