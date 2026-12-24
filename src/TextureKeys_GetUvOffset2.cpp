#include "game/texture_keys_funcs.h"

unsigned short TextureKeys_GetUvOffset2(char *p)
{
    return *(unsigned short *)(p - 2);
}
