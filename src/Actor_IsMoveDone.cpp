#include "game/actor.h"

extern "C" int Actor_IsMoveDone(Actor* p0){ if (p0->moving != 0) { return 0; } return 0x1; }
