#include "game/battle.h"
extern "C" int func_088424A4(BattleUnit *, int, int);
extern "C" int func_0884270C(BattleUnit *, int);
extern "C" int func_0884EE44(Battle *b, int i, int x, int y)
{
    BattleUnit *u = Battle_UnitAt(b->units, i);
    int r = func_088424A4(u, x, y);
    *(int *)((char *)u + 0x1124) = func_0884270C(u, r);
    return r;
}
