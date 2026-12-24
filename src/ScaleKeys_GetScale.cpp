#include "game/scale_keys_funcs.h"

float ScaleKeys_GetScale(char *p)
{
    return *(float *)(p - 16);
}
