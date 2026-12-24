#include "game/force_keys_funcs.h"

float ForceKeys_GetRandom(char *p)
{
    p -= 4;
    return *(float *)p;
}
