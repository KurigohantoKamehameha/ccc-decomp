extern "C" {

#include "game/battle.h"

extern void func_08854214(Battle *);
extern void func_088503B0(Battle *);

void func_0884C804(Battle *battle)
{
    unsigned char ready = (battle->f42C || battle->f430) ? 0 : 1;
    if (ready) func_08854214(battle);
    else func_088503B0(battle);
}

}
