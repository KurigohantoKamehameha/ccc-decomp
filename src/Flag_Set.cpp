#include "game/flag_funcs.h"

extern "C" {
#define FL ((unsigned int *)0x08B28E4C)

void Flag_Set(int id, int enabled)
{
    if (id < 0)
        return;
    int index = id / 32;
    int bit = id;
    unsigned int value = FL[index];
    int position = bit % 32;
    unsigned int mask = 1 << position;
    if (enabled)
        value |= mask;
    else
        value &= ~mask;
    FL[index] = value;
}
}
