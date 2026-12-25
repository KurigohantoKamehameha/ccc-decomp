#include "game/color_keys_funcs.h"

unsigned short ColorKeys_GetBlend(void *keys)
{
    return (*(unsigned short *)((char *)keys + -0x14));
}

float ColorKeys_GetRandomR(char *keys)
{
    return *(float *)(keys - 16);
}

float ColorKeys_GetRandomG(void *keys)
{
    return (*(float *)((char *)keys + -0xC));
}

float ColorKeys_GetRandomB(char *keys)
{
    return *(float *)(keys - 8);
}

float ColorKeys_GetRandomA(void *keys)
{
    return (*(float *)((char *)keys + -4));
}
