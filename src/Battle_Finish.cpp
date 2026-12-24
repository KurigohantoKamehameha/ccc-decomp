#include "game/battle_funcs.h"

void Battle_Finish(int p0)
{
    Battle_DecideResult((Battle *)p0);
    Battle_RunSubScript((void *)p0, 6);
}
