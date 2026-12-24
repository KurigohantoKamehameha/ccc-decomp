#include "game/direction_keys_funcs.h"

unsigned short DirectionKeys_GetAttachKind(char *p)
{
    p -= 2;
    return *(unsigned short *)p;
}
