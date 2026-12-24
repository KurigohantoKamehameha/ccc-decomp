#include "game/actor_motion.h"

extern "C" void LookAt_EnablePitch(ActorMotion* s){ s->f238 &= ~0x1; }
