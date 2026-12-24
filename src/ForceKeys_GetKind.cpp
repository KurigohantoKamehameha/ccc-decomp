#include "game/force_keys_funcs.h"

unsigned short ForceKeys_GetKind(char *p)
{
    p -= 6;
    return *(unsigned short *)p;
}
