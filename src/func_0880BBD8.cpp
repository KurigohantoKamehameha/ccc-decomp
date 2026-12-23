#include "game/actor.h"

extern "C" int func_0895B274(int);
extern "C" void func_0880BBD8(Actor* p0){ if (p0->fx == 0) { return; } func_0895B274(p0->fx); p0->fx = 0; return; }
