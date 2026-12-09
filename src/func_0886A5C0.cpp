extern "C" {
#include "game/battle.h"
}
struct U { char p[0x14]; int f14; };
extern "C" int func_08866618(U *, int); extern "C" void *func_0883CC1C(int); extern "C" void func_0884AE8C(void *, int); extern "C" void func_0884AEF8(void *, int);
extern "C" int func_0886A5C0(U *u, int a, int b, int c){ Battle *bt = Battle_Get(); if (!bt) { return 0; } { int act = Battle_CurAction(bt); if (act == 11 || act == 12) { if (act == 11 && u->f14 == 0) { return 0; } if (act == 12 && u->f14 == 1) { return 0; } } } if (!func_08866618(u, c)) { return 0; } for (int i = 0; i < 3; i++) { void *x = func_0883CC1C(i); if (x) { if (a == 0) func_0884AE8C(x, b); else if (a == 1) func_0884AEF8(x, b); } } return 0; }
