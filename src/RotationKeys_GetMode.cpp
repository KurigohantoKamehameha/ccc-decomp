#include "game/rotation_keys_funcs.h"

unsigned short RotationKeys_GetMode(char *p)
{
    p -= 16;
    return *(unsigned short *)p;
}
