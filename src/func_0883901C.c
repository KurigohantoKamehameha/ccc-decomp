#include "game/battle.h"

int func_088423E0(BattleUnit *); int func_0884F118(Battle *, void *); void func_08857ABC(int, void *, void *); int Battle_HasRevive(Battle *); void Battle_StartRevive(Battle *);
int func_0883901C(Battle *o){ BattleUnit **units = o->units; int r = 0; if (func_088423E0(units[1]) && !func_0884F118(o, 0)) { func_08857ABC(o->hud, 0, 0); if (Battle_HasRevive(o)) { o->f32C |= 0x20; Battle_StartRevive(o); } else { o->f32C &= ~0x100; o->f32C |= 1; } } return r; }
