#include "game/battle_unit.h"

int func_08844738(BattleUnit *);
void func_08841760(BattleUnit *, int);
void func_08841D80(BattleUnit *o)
{
    int r = 0;
    if (o->f9C == 1001 && func_08844738(o) == 0)
        r = 1;
    else if (o->f9C == 1002 && func_08844738(o) != 0)
        r = 1;
    if (r)
        func_08841760(o, 0);
}
