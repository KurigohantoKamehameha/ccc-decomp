#include "game/direction_keys_funcs.h"

int DirectionKeys_GetMode(char *p)
{
    p -= 8;
    return *(int *)p;
}
