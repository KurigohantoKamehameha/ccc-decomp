extern "C" {
#include "game/battle.h"
struct BattleUnit { int kind; };
extern int func_08828638(int, int);
extern int Item_CountOwnedInCategory(int);
extern int func_08855394(int);

int func_08855420(int k)
{
    int r = 0;
    switch (k) {
    case 2: r = Item_CountOwnedInCategory(0); break;
    case 1: {
        Battle *b = Battle_Get();
        if (b && Battle_UnitAt(b->units, 2)) r = func_08828638(Battle_UnitAt(b->units, 2)->kind, 0);
        break;
    }
    case 0: r = func_08855394(0); break;
    }
    return r;
}

}
