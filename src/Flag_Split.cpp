#include "game/flag_funcs.h"

void Flag_Split(unsigned int a, int *q, int *r)
{
    int x = a >> 5, y = a & 0x1F;
    *q = x;
    *r = y;
}
