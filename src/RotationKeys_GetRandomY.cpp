#include "game/rotation_keys_funcs.h"

float RotationKeys_GetRandomY(char *p)
{
    p -= 8;
    return *(float *)p;
}
