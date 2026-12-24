#include "game/position_keys_funcs.h"

unsigned short PositionKeys_GetAttachKind(char *p)
{
    return *(unsigned short *)(p - 2);
}
