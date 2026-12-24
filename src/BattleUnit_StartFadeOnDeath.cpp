#include "game/battle_unit_funcs.h"

extern "C" {
typedef struct F F;

struct F {
    char pad[0x110];
    int f;
    int g;
    int h;
    int i;
};

extern void BattleUnit_StartFadeOnDeath(BattleUnit *battleUnit, unsigned char on, int v)
{
    int new_var;
    int new_var2;
    if (on) {
        ((F *)battleUnit)->f |= 1;
    } else {
        new_var2 = 2;
        ((F *)battleUnit)->f |= new_var2;
    }
    new_var = ((F *)battleUnit)->f;
    ((F *)battleUnit)->f = new_var;
    ((F *)battleUnit)->h = v;
    ((F *)battleUnit)->g = 0;
    ((F *)battleUnit)->i = 1;
}
}
