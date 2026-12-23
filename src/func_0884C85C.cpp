#include "game/battle.h"

extern "C" void func_08850208(Battle *); extern "C" void func_088504B0(Battle *);
extern "C" void func_0884C85C(Battle *s){ if (s->f42C == 0 && s->f430 == 0) { func_08850208(s); return; } func_088504B0(s); }
