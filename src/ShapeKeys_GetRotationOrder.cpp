#include "game/shape_keys_funcs.h"

int ShapeKeys_GetRotationOrder(char *p)
{
    p -= 8;
    return *(int *)p;
}
