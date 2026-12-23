#include "game/battle_unit.h"

extern int func_0883FE08(int);
extern int func_0883FE44(int);
int func_088442A4(BattleUnit *u)
{
    int result = 0;
    switch (u->state) {
    case 1:
        if (!func_0883FE08(u->kind) && u->moveLength >= u->moveTime)
            result = 1;
        break;
    case 2:
        if (!func_0883FE44(u->kind) && u->moveLength >= u->moveTime)
            result = 1;
        break;
    }
    return result;
}
