#include "game/area_funcs.h"
#include "game/flag_funcs.h"
#include "game/save.h"

#define FL ((unsigned int *)0x08B28E4C)

void Flag_Set(int id, int enabled)
{
    if (id < 0)
        return;
    int index = id / 32;
    int bit = id;
    unsigned int value = FL[index];
    int position = bit % 32;
    unsigned int mask = 1 << position;
    if (enabled)
        value |= mask;
    else
        value &= ~mask;
    FL[index] = value;
}

#define GetFL ((int *)0x08B28E4C)

int Flag_Get(int id)
{
    if (id < 0)
        return 0;
    int index = id / 32;
    int bit = id % 32;
    return GetFL[index] & (1 << bit);
}

void Flag_SetRareTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x8E9, 1);
}

void Flag_SetTreasure(int arg0)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xA79, 1);
}

int Flag_GetRareTreasure(int id)
{
    if (id == -1)
        return 0;
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + id + 0x8E9);
}

int Flag_GetTreasure(int arg0)
{
    int temp_a0;

    temp_a0 = Area_GetSaveIndex(g_GameState.area);
    if (arg0 != -1) {
        return Flag_Get((temp_a0 << 5) + arg0 + 0xA79);
    }
    return 0;
}

void Flag_SetObjTaken(int arg0, int arg1)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) << 5) + arg0 + 0xE39, 1);
}

void Flag_SetDoor(int arg0, int enabled)
{
    int var_s1;

    if (g_GameState.area != 0x6E) {
        var_s1 = (Area_GetFloor(g_GameState.area) * 0xA) + arg0 + 0x12D6;
    } else {
        var_s1 = arg0 + 0x13EA;
    }
    Flag_Set(var_s1, enabled);
}

int Flag_GetDoor(int id)
{
    if (g_GameState.area != 0x6E)
        id = Area_GetFloor(g_GameState.area) * 10 + id + 0x12D6;
    else
        id += 0x13EA;
    return Flag_Get(id);
}

struct S {
    char pad[0x14B7];
    char v[4];
};

int Flag_GetObject(void *sArg)
{
    S *s = (S *)sArg;
    return Flag_Get((int)(s->v));
}

void Flag_SetShieldLv1(int arg0, int enabled)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019, enabled);
}

int Flag_GetShieldLv1(int arg0)
{
    return Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019);
}

void Flag_SetShieldLv2(int arg0, int enabled)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x107D, enabled);
}

int Flag_GetShieldLv2(int arg0)
{
    return Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x107D);
}

void Flag_SetShieldLv3(int arg0, int enabled)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x10E1, enabled);
}

int Flag_GetShieldLv3(int arg0)
{
    return Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x10E1);
}

void Flag_SetFloorObject(int p0, int enabled)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    Flag_Set((((r0 + r0) + p0) + 4421), enabled);
}

void Flag_SetFloorObjectInArea(int p0, int p1, int enabled)
{
    int r0 = Area_GetSaveIndex(p0);
    Flag_Set((((r0 + r0) + p1) + 4421), enabled);
}

int Flag_GetFloorObject(int p0)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    int r1 = Flag_Get((((r0 + r0) + p0) + 4421));
    return r1;
}

void Flag_SetJinakoDoor(int arg0, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D, enabled);
}

void Flag_SetJinakoDoorInArea(void *a, int b, int enabled)
{
    Flag_Set(Area_GetSaveIndex((int)a) + b + 0x115D, enabled);
}

int Flag_GetJinakoDoor(int arg0)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) + arg0 + 0x115D);
}

void Flag_SetAreaFloor(int area, int enabled)
{
}

int Flag_GetAreaFloor(int area)
{
    int r0 = Area_GetFloorTextId(g_GameState.area);
    int r1 = Flag_Get(r0);
    return r1;
}

void Flag_SetShield(int arg0, int enabled)
{
    Flag_Set((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019, enabled);
}

int Flag_GetShield(int arg0)
{
    return Flag_Get((Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1019);
}

void Flag_SetShieldInArea(int arg0, int arg1, int enabled)
{
    Flag_Set((Area_GetSaveIndex(arg0) * 0xA) + arg1 + 0x1019, enabled);
}

void Flag_SetSwitch(int arg0, int enabled)
{
    int var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    Flag_Set(var_a0, enabled);
}

int Flag_GetSwitch(int arg0)
{
    int var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    return Flag_Get(var_a0);
}

void Flag_Split(unsigned int a, int *q, int *r)
{
    int x = a >> 5, y = a & 0x1F;
    *q = x;
    *r = y;
}
