#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/area_shape_funcs.h"
#include "game/equip_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/money_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/text_funcs.h"
#include "game/treasure_funcs.h"
#include "game/treasure_globals.h"
#include "game/var_funcs.h"

void Treasure_SetTextVars(int itemKind, int itemId, int amount)
{
    Text_SetNumberVar(0, itemKind);
    Text_SetNumberVar(0x1, itemId);
    Text_SetNumberVar(0x2, amount);
}

void Treasure_Init(void)
{
    g_TreasureTable = 0;
}

void Treasure_Release(void)
{
    if (g_TreasureTable == 0) {
        return;
    }
    File_Free((void *)g_TreasureTable);
    g_TreasureTable = 0;
}

int Treasure_Load(int path)
{
    int table = (int)File_Load((const char *)path, 0, 0, -1, 0, 0);
    g_TreasureTable = (TreasureEntry *)table;
    return table;
}

TreasureEntry *Treasure_GetTable(void)
{
    return g_TreasureTable;
}

int Treasure_GetMessageKind(int itemKind, int itemId, int isFull)
{
    switch (Item_GetIconKind(itemKind, itemId)) {
    case 1:
        if (isFull) {
            return 3;
        }
        return 1;
    case 2:
        if (isFull) {
            return 6;
        }
        return 5;
    case 3:
        return 7;
    case 4:
        if (isFull) {
            return 9;
        }
        return 8;
    case 5:
        return 4;
    }
    return 2;
}

struct S2;

struct S2 {
    char pad0[0x28];
    int id;
};

int Treasure_OpenByGroup(Script *script, int groupId)
{
    AreaShape *areaShape = AreaShape_FindByGroup(groupId);
    if (areaShape == 0) {
        return 0;
    }
    int result = Treasure_Open((int)script, (((((S2 *)areaShape->shape)->id & 0xFFFF) << 16) >> 16));
    return result;
}

unsigned int Treasure_GiveItem(unsigned int itemKind, unsigned int itemId, unsigned int amount)
{
    int zv_ = 0;
    int addResult;
    unsigned int msgKind;

    if ((itemKind & itemId) == 0xffffffff) {
        Money_Add(amount);
        msgKind = 2;
    } else {
        addResult = Inventory_Add(itemKind, itemId, amount);
        if (addResult == 2) {
            msgKind = Treasure_GetMessageKind(itemKind, itemId, 1);
        } else {
            msgKind = Treasure_GetMessageKind(itemKind, itemId, 0);
        }
    }
    Treasure_SetTextVars(itemKind, itemId, amount);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x17, zv_, 0, 0x7f, 0x40);
    return msgKind;
}

struct TreasureEntry {
    short silent;
    short flagId;
    int valid;
    int itemKind;
    int itemId;
    int amount;
};

inline void PlaySe(int id, bool flag = false)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, flag, 0, 0x7F, 0x40);
}

int Treasure_Open(int unused, int shapeId)
{
    EquipParam *equip = 0;
    TreasureEntry *table = g_TreasureTable;
    AreaShape *areaShape = (AreaShape *)AreaShape_FindById(shapeId);
    if (!table)
        return 0;
    int index = areaShape->shape->id >> 16;
    if (index == -1)
        return 0;
    TreasureEntry *treasure = &table[index];
    if (!treasure->valid)
        return 0;
    int result;
    if (treasure->itemKind == -1 && treasure->itemId == -1) {
        Money_Add(treasure->amount);
        result = 2;
    } else {
        int addResult = Inventory_Add(treasure->itemKind, treasure->itemId, treasure->amount);
        if (addResult == 2)
            result = Treasure_GetMessageKind(treasure->itemKind, treasure->itemId, 1);
        else
            result = Treasure_GetMessageKind(treasure->itemKind, treasure->itemId, 0);
    }
    FieldObj *fieldObj = areaShape->fieldObj;
    if (FieldObj_IsRareTreasure(fieldObj)) {
        Flag_SetRareTreasure(treasure->flagId);
        Var_AddClamp(VAR_RARE_TREASURES, 1, 0, 9999999);
    } else {
        Flag_SetTreasure(treasure->flagId);
    }
    Treasure_SetTextVars(treasure->itemKind, treasure->itemId, treasure->amount);
    areaShape->fieldObj->flags |= 0x40020;
    AreaShape_Delete(areaShape);
    Actor *player = Actor_FindByKind(0);
    equip = Equip_Find(treasure->itemKind, treasure->itemId);
    if (!treasure->silent) {
        ItemParam *item = Item_Find(treasure->itemKind, treasure->itemId);
        int value = 0;
        if (((treasure->itemKind << 16) | treasure->itemId) == 0xC0005)
            result = 10;
        if (result != 2) {
            if (item)
                value = item->price;
            else if (equip)
                value = equip->price;
        } else {
            value = treasure->amount;
        }
        if (FieldObj_IsRareTreasure(fieldObj) && equip)
            player->aiEvents |= 0x200000;
        else if (FieldObj_IsRareTreasure(fieldObj))
            player->aiEvents |= 0x1000;
        else if (value < 100)
            player->aiEvents |= 0x100000;
        else if (((treasure->itemKind << 16) | treasure->itemId) == 0xC0005)
            player->aiEvents |= 0x2000000;
        else
            player->aiEvents |= 8;
        player->treasureCount++;
    }
    PlaySe(0x40);
    Var_AddClamp(VAR_TREASURES_OPENED, 1, 0, 9999999);
    return result;
}
