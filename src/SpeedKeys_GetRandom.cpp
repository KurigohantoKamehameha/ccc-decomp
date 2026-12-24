#include "game/speed_keys_funcs.h"

float SpeedKeys_GetRandom(char *p)
{
    return *(float *)(p - 4);
}
