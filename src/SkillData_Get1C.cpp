#include "game/skill_data_funcs.h"

extern "C" unsigned char *g_SkillDataTbl;

short SkillData_Get1C(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x1C;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}
