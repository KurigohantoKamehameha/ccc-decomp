#include "game/addr.h"
#include "game/skill_data_funcs.h"
#include "game/skill_data_globals.h"
#include "game/skill_entry_funcs.h"

short SkillData_Get04(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 4;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get06(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 6;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get08(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 8;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get0A(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0xA;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get0C(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0xC;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get0E(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0xE;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

int SkillData_Get10(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x10;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get12(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x12;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get14(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x14;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get16(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x16;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get18(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x18;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get1A(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x1A;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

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

short SkillData_Get1E(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x1E;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get20(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x20;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get22(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x22;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get24(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x24;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get26(Addr i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x26;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

short SkillData_Get28(int i)
{
    if (i < 0 || i >= 0x212)
        return -1;

    union {
        unsigned char b[2];
        unsigned short s;
    } u;

    unsigned char *p = g_SkillDataTbl + i * 48 + 0x28;
    u.b[0] = p[0];
    u.b[1] = p[1];
    return (short)u.s;
}

struct Item {
    short id, count;
};

struct Rec {
    short v[5];
    short id, count;
    short w[3];
};

int SkillEntry_GetIfUnlocked(Item *item, int level, unsigned char ignoresLevel)
{
    Rec entry;
    short id = item->id, requiredLevel = item->count;
    entry.id = id;
    entry.count = requiredLevel;
    int result = -1;
    if (entry.id != -1) {
        if (entry.count > 0) {
            if (level < entry.count && !ignoresLevel)
                return result;
            result = entry.id;
        } else
            result = entry.id;
    }
    return result;
}
