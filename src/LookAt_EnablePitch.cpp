#include "game/actor_motion.h"

extern "C" void LookAt_EnablePitch(ActorMotion *motion)
{
    motion->flags &= ~1;
}
