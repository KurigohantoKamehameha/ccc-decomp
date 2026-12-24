#include "game/battle.h"
#include "game/actor.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

extern "C" {
int BattleUnit_GetAtkId(BattleUnit *unit, int idx)
{
    int r = -1;
    short *a = 0;
    short *b = 0;
    switch (Chara_GetKind(unit->actor)) {
    case 1:
        a = (short *)unit->actor->skillTable;
        break;
    case 2:
        b = (short *)unit->actor->skillTable;
        break;
    }
    if (!a && !b)
        return -1;
    switch (idx) {
    case 0:
        if (a && a[0] != -1)
            r = a[0];
        else if (b && b[0] != -1)
            r = b[0];
        break;
    case 1:
        if (a && a[1] != -1)
            r = a[1];
        else if (b && b[1] != -1)
            r = b[1];
        break;
    case 2:
        if (a && a[2] != -1)
            r = a[2];
        else if (b && b[2] != -1)
            r = b[2];
        break;
    case 3:
        if (a && a[3] != -1)
            r = a[3];
        else if (b && b[3] != -1)
            r = b[3];
        break;
    case 4:
        if (a && a[4] != -1)
            r = a[4];
        else if (b && b[4] != -1)
            r = b[4];
        break;
    case 5:
        if (a && a[5] != -1)
            r = a[5];
        else if (b && b[5] != -1)
            r = b[5];
        break;
    case 6:
        if (a && a[6] != -1)
            r = a[6];
        else if (b && b[6] != -1)
            r = b[6];
        break;
    case 7:
        if (a && a[7] != -1)
            r = a[7];
        else if (b && b[7] != -1)
            r = b[7];
        break;
    case 8:
        if (a && a[8] != -1)
            r = a[8];
        else if (b && b[8] != -1)
            r = b[8];
        break;
    case 9:
        if (a && a[9] != -1)
            r = a[9];
        else if (b && b[9] != -1)
            r = b[9];
        break;
    case 10:
        if (a && a[10] != -1)
            r = a[10];
        else if (b && b[10] != -1)
            r = b[10];
        break;
    default:
        r = -1;
        break;
    }
    return r;
}
}
