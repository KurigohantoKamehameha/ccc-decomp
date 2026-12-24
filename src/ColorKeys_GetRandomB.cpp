#include "game/color_keys_funcs.h"

float ColorKeys_GetRandomB(char *p)
{
    return *(float *)(p - 8);
}
