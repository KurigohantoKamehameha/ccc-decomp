#include "game/actor.h"

extern "C" void Actor_TickCooldown(Actor* p0){ if (p0->cooldown <= 0) { return; } p0->cooldown = (p0->cooldown - 1); if (p0->cooldown > 0) { return; } p0->cooldown = 0; return; }
