#include "game/area_funcs.h"
#include "game/flag_funcs.h"
#include "game/flag_ranges.h"
#include "game/save.h"
#include "game/story_funcs.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

#ifdef CCC_PORT
extern unsigned int g_Flags[256];
#else
#define g_Flags ((unsigned int *)0x08B28E4C)
#endif

void Flag_Set(int id, int enabled)
{
    if (id < 0)
        return;
    int index = id / 32;
    int bit = id;
    unsigned int value = g_Flags[index];
    int position = bit % 32;
    unsigned int mask = 1 << position;
    if (enabled)
        value |= mask;
    else
        value &= ~mask;
    g_Flags[index] = value;
}

int Flag_Get(int id)
{
    if (id < 0)
        return 0;
    int index = id / 32;
    int bit = id % 32;
    return g_Flags[index] & (1 << bit);
}

void Flag_SetRareTreasure(int index)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_RARE_TREASURE, 1);
}

void Flag_SetTreasure(int index)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 32 + index + FLAGS_TREASURE, 1);
}

int Flag_GetRareTreasure(int index)
{
    if (index == -1)
        return 0;
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_RARE_TREASURE);
}

int Flag_GetTreasure(int index)
{
    int saveIndex = Area_GetSaveIndex(g_GameState.area);
    if (index != -1)
        return Flag_Get(saveIndex * 32 + index + FLAGS_TREASURE);
    return 0;
}

void Flag_SetObjTaken(int index, int)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 32 + index + FLAGS_OBJECT_TAKEN, 1);
}

void Flag_SetDoor(int index, int enabled)
{
    int id;
    if (g_GameState.area != 110)
        id = Area_GetFloor(g_GameState.area) * 10 + index + FLAGS_DOOR;
    else
        id = index + FLAGS_DOOR_AREA_110;
    Flag_Set(id, enabled);
}

int Flag_GetDoor(int id)
{
    if (g_GameState.area != 110)
        id = Area_GetFloor(g_GameState.area) * 10 + id + FLAGS_DOOR;
    else
        id += FLAGS_DOOR_AREA_110;
    return Flag_Get(id);
}

int Flag_GetObject(int index)
{
    return Flag_Get(index + FLAGS_OBJECT);
}

void Flag_SetShieldLv1(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV1, enabled);
}

int Flag_GetShieldLv1(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV1);
}

void Flag_SetShieldLv2(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV2, enabled);
}

int Flag_GetShieldLv2(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV2);
}

void Flag_SetShieldLv3(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV3, enabled);
}

int Flag_GetShieldLv3(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV3);
}

void Flag_SetFloorObject(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 2 + index + FLAGS_FLOOR_OBJECT, enabled);
}

void Flag_SetFloorObjectInArea(int area, int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(area) * 2 + index + FLAGS_FLOOR_OBJECT, enabled);
}

int Flag_GetFloorObject(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 2 + index + FLAGS_FLOOR_OBJECT);
}

void Flag_SetJinakoDoor(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) + index + FLAGS_JINAKO_DOOR, enabled);
}

void Flag_SetJinakoDoorInArea(int area, int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(area) + index + FLAGS_JINAKO_DOOR, enabled);
}

int Flag_GetJinakoDoor(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) + index + FLAGS_JINAKO_DOOR);
}

void Flag_SetAreaFloor(int area, int enabled)
{
}

// Original bug: ignores its parameter and always uses the current area
int Flag_GetAreaFloor(int area)
{
    return Flag_Get(Area_GetFloorTextId(g_GameState.area));
}

void Flag_SetShield(int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV1, enabled);
}

int Flag_GetShield(int index)
{
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SHIELD_LV1);
}

void Flag_SetShieldInArea(int area, int index, int enabled)
{
    Flag_Set(Area_GetSaveIndex(area) * 10 + index + FLAGS_SHIELD_LV1, enabled);
}

void Flag_SetSwitch(int index, int enabled)
{
    int id = Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SWITCH;
    if (g_GameState.area == 110)
        id = index + FLAGS_SWITCH_AREA_110;
    Flag_Set(id, enabled);
}

int Flag_GetSwitch(int index)
{
    int id = Area_GetSaveIndex(g_GameState.area) * 10 + index + FLAGS_SWITCH;
    if (g_GameState.area == 110)
        id = index + FLAGS_SWITCH_AREA_110;
    return Flag_Get(id);
}

void Flag_Split(unsigned int id, int *index, int *bit)
{
    int quotient = id / 32, remainder = id % 32;
    *index = quotient;
    *bit = remainder;
}

void Flag_SetObject(int index, int enabled)
{
    Flag_Set(index + FLAGS_OBJECT, enabled);
}

bool Story_IsEarly(void)
{
    bool early = true;
    if (Var_Get(VAR_STORY_PROGRESS) >= 0x11DA)
        early = false;
    return early;
}
