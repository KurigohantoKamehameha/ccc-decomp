#include "game/scale_keys_funcs.h"

float ScaleKeys_GetRandomY(char *p)
{
    return *(float *)(p - 8);
}
