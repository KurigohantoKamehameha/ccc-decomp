#include "game/color_keys_funcs.h"

typedef struct ColorKeyHeader {
    unsigned short blend;
    unsigned short pad02;
    float randomR;
    float randomG;
    float randomB;
    float randomA;
} ColorKeyHeader;

unsigned short ColorKeys_GetBlend(void *keys)
{
    return ((ColorKeyHeader *)keys)[-1].blend;
}

float ColorKeys_GetRandomR(char *keys)
{
    return ((ColorKeyHeader *)keys)[-1].randomR;
}

float ColorKeys_GetRandomG(void *keys)
{
    return ((ColorKeyHeader *)keys)[-1].randomG;
}

float ColorKeys_GetRandomB(char *keys)
{
    return ((ColorKeyHeader *)keys)[-1].randomB;
}

float ColorKeys_GetRandomA(void *keys)
{
    return ((ColorKeyHeader *)keys)[-1].randomA;
}
