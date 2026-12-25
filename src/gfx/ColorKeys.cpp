#include "game/color_keys_funcs.h"

unsigned short ColorKeys_GetBlend(void *arg0)
{
    return (*(unsigned short *)((char *)arg0 + -0x14));
}

float ColorKeys_GetRandomR(char *p)
{
    return *(float *)(p - 16);
}

float ColorKeys_GetRandomG(void *arg0)
{
    return (*(float *)((char *)arg0 + -0xC));
}

float ColorKeys_GetRandomB(char *p)
{
    return *(float *)(p - 8);
}

float ColorKeys_GetRandomA(void *arg0)
{
    return (*(float *)((char *)arg0 + -4));
}
