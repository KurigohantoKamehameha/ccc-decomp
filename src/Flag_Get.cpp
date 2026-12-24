#include "game/flag_funcs.h"

extern "C" {
#define FL ((int *)0x08B28E4C)

int Flag_Get(int id)
{
    if (id < 0)
        return 0;
    int index = id / 32;
    int bit = id % 32;
    return FL[index] & (1 << bit);
}
}
