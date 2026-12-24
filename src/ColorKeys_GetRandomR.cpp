#include "game/color_keys_funcs.h"

float ColorKeys_GetRandomR(char *p)
{
    return *(float *)(p - 16);
}
