#include "game/actor.h"

extern "C" void LookAt_EnablePitch(void*);
extern "C" void Actor_EnableLookPitch(Actor *actor)
{
    LookAt_EnablePitch(((char *)&actor->motion));
}
