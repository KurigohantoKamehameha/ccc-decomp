#include "game/actor_motion.h"

extern "C" void LookAt_EnablePitch(ActorMotion* s){ s->flags &= ~0x1; }
