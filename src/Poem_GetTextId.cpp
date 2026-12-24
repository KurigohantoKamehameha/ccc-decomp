#include "game/poem_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Poem_GetTextId(Poem *poem)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)poem + 0x144));
    if ((temp_a0 >= 0) && (temp_a0 < 9)) {
        return temp_a0 + 0x186;
    }
    return -1;
}

#ifdef __cplusplus
}
#endif
