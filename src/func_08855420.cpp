#include "game/funcs.h"
extern "C" {
#include "game/battle.h"
extern int Master_CountEquipSkills(struct Actor *, int);
extern int func_08855394(int);

int func_08855420(int k)
{
    int r = 0;
    switch (k) {
    case 2: r = Item_CountOwnedInCategory(0); break;
    case 1: {
        Battle *b = Battle_Get();
        if (b && Battle_UnitAt(b->units, 2)) r = Master_CountEquipSkills(Battle_UnitAt(b->units, 2)->actor, 0);
        break;
    }
    case 0: r = func_08855394(0); break;
    }
    return r;
}

}
