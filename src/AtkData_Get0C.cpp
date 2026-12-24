#include "game/atk_data_funcs.h"

extern "C" unsigned char *g_AtkDataTbl;

short AtkData_Get0C(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 0xC;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}
