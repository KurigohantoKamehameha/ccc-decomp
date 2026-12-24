#include "game/offset_keys_funcs.h"

unsigned short OffsetKeys_IsScaled(char *p)
{
    return *(unsigned short *)(p - 2);
}
