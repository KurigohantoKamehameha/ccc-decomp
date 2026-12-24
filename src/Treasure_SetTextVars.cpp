#include "game/treasure_funcs.h"

extern "C" int Text_SetNumberVar(int, int);

void Treasure_SetTextVars(int p0, int p1, int p2)
{
    Text_SetNumberVar(0, p0);
    Text_SetNumberVar(0x1, p1);
    Text_SetNumberVar(0x2, p2);
}
