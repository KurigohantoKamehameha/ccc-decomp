extern "C" {
#include "game/battle.h"
}
extern "C" int func_0883FB48(void); extern "C" void func_0883CA78(void); extern "C" void func_088427BC(BattleUnit *); extern "C" void func_08956A0C(void); extern "C" void func_0896C314(void *);
extern "C" void func_088503B0(Battle *b){ switch (b->f430) { case 1: if (func_0883FB48()) b->f430++; break; case 2: func_0883CA78(); b->f430++; break; case 3: if (!b->f434) { for (int i = 0; i < 4; i++) { BattleUnit *u = Battle_UnitAt(b->units, i); if (u) func_088427BC(u); } func_08956A0C(); func_0896C314(0); b->f434 = 1; } break; } }
