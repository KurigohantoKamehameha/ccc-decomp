#include "game/force_keys_funcs.h"

unsigned short ForceKeys_IsAccelerating(char *p)
{
    p -= 8;
    return *(unsigned short *)p;
}
