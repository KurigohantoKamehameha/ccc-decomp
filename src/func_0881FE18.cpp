#include "game/actor.h"

extern "C" int func_08810448(void *, int);
extern "C" void func_0881FE18(Actor* p0){ if (p0->f8CC == 0) { return; } func_08810448(p0->f8CC, 0x3); p0->f8CC = 0; return; }
