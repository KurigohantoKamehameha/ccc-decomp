#include "game/rotation_keys_funcs.h"

float RotationKeys_GetRandomZ(char *p)
{
    p -= 4;
    return *(float *)p;
}
