#include "game/shadow_funcs.h"

unsigned int *Shadow_WriteAddress(unsigned int *p, int a, int b, int c, unsigned int d)
{
    *p++ = (a << 24) | (((d >> 24) & 0xF) << 16) | c;
    *p++ = (b << 24) | (d & 0xFFFFFF);
    return p;
}
