#include "game/shape_keys_funcs.h"

unsigned short ShapeKeys_GetShape(char *p)
{
    p -= 4;
    return *(unsigned short *)p;
}
