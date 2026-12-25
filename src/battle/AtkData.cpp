#include "game/atk_data_funcs.h"
#include "game/atk_data_globals.h"

short AtkData_Get00(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short AtkData_Get02(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 2;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short AtkData_Get04(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 4;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short AtkData_Get06(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 6;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short AtkData_Get08(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 8;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short AtkData_Get0A(int i)
{
    if (i < 0 || i >= 0x346)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_AtkDataTbl + i * 14 + 0xA;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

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
