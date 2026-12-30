#include "game/atk_data_funcs.h"
#include "game/atk_data_globals.h"
#include "game/enemy_atk_funcs.h"
#include "game/enemy_atk_globals.h"
#include "game/libc_funcs.h"
#include "game/servant_atk_funcs.h"
#include "game/servant_atk_globals.h"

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

typedef struct AtkEnt {
    char b[0x3A];
} AtkEnt;

int ServantAtk_Get(void *out, int id)
{
    if (id < 0x28 || id >= 0x96) {
        memset(out, 0, sizeof(AtkEnt));
        return 0;
    }
    id -= 0x28;
    memcpy(out, &((AtkEnt *)g_ServantAtkTbl)[id], sizeof(AtkEnt));
    return 1;
}

unsigned int EnemyAtk_Get(unsigned int *param_1, int param_2)
{
    int new_var;
    if (param_2 < 0x96) {
        memset(param_1, 0, 0x36);
        return 0;
    }
    new_var = -0x96;
    memcpy(param_1, (void *)(g_EnemyAtkTbl + ((param_2 + new_var) * 0x36)), 0x36);
    return 1;
}
