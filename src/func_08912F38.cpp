#include "game/funcs.h"
struct SO { char pad[0xA4]; int ids[0xF1]; };
extern "C" void func_08912F08(SO*);
extern "C" int func_08912F38(SO* o){ int r = 1; int i; func_08912F08(o); for (i = 0; i < 0xF1; i++) { if (o->ids[i] != -1) Sound_FreeBank((int)(o), i); } return r; }
