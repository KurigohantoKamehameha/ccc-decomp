#include "game/battle.h"
#include "game/battle_funcs.h"

struct K2 {
    char pad[0x18];
    int t;
};

struct KS {
    int x;
    struct K2 *k;
};

unsigned char Battle_IsKind27LastTurn(Battle *battle)
{
    struct KS *a = ((struct KS *)&battle->units);
    return a->k->t == 0x27 && battle->turn == 10;
}
