#include "game/rotation_keys_funcs.h"

float RotationKeys_GetRandomX(char *p)
{
    p -= 12;
    return *(float *)p;
}
