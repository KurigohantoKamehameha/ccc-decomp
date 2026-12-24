#include "game/shape_keys_funcs.h"

unsigned short ShapeKeys_IsAttachRotated(char *p)
{
    p -= 2;
    return *(unsigned short *)p;
}
