#include "game/script.h"

extern "C" int func_08966F90(void);
extern "C" int *ScriptOp_31(Script *s){ if (((*s->pc >> 8) & 0xFF) == 0) { int v = func_08966F90(); s->res = v; s->res2 = v; s->pc++; } return s->pc; }
