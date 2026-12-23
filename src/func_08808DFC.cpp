#include "game/actor.h"

extern "C" int func_08808DFC(Actor* p0){ if (p0->leader != 0) { return (int)p0->leader; } if (p0->partner != 0) { return (int)p0->partner; } return 0; }
