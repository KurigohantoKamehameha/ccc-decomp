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
#include "game/treasure_funcs.h"
#include "game/treasure_globals.h"
#include "game/var_funcs.h"

extern "C" {
extern int Text_SetNumberVar(int, int);
}

void Treasure_SetTextVars(int p0, int p1, int p2)
{
    Text_SetNumberVar(0, p0);
    Text_SetNumberVar(0x1, p1);
    Text_SetNumberVar(0x2, p2);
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

int Treasure_Load(int p0)
{
    int r0 = (int)File_Load((const char *)p0, 0, 0, -1, 0, 0);
    g_TreasureTable = (TreasureEntry *)r0;
    return r0;
}

TreasureEntry *Treasure_GetTable(void)
{
    return g_TreasureTable;
}

int Treasure_GetMessageKind(int a, int b, int c)
{
    switch (Item_GetIconKind(a, b)) {
    case 1:
        if (c) {
            return 3;
        }
        return 1;
    case 2:
        if (c) {
            return 6;
        }
        return 5;
    case 3:
        return 7;
    case 4:
        if (c) {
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

int Treasure_OpenByGroup(Script *script, int p1)
{
    AreaShape *r0 = AreaShape_FindByGroup(p1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Treasure_Open((int)script, (((((S2 *)r0->shape)->id & 0xFFFF) << 16) >> 16));
    return r1;
}

unsigned int Treasure_GiveItem(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    int zv_ = 0;
    int iVar1;
    unsigned int uVar2;

    if ((param_1 & param_2) == 0xffffffff) {
        Money_Add(param_3);
        uVar2 = 2;
    } else {
        iVar1 = Inventory_Add(param_1, param_2, param_3);
        if (iVar1 == 2) {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 1);
        } else {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 0);
        }
    }
    Treasure_SetTextVars(param_1, param_2, param_3);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x17, zv_, 0, 0x7f, 0x40);
    return uVar2;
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

int Treasure_Open(int unused, int a1)
{
    EquipParam *eq = 0;
    TreasureEntry *tbl = g_TreasureTable;
    AreaShape *obj = (AreaShape *)AreaShape_FindById(a1);
    if (!tbl)
        return 0;
    int idx = obj->shape->id >> 16;
    if (idx == -1)
        return 0;
    TreasureEntry *treasure = &tbl[idx];
    if (!treasure->valid)
        return 0;
    int res;
    if (treasure->itemKind == -1 && treasure->itemId == -1) {
        Money_Add(treasure->amount);
        res = 2;
    } else {
        int r = Inventory_Add(treasure->itemKind, treasure->itemId, treasure->amount);
        if (r == 2)
            res = Treasure_GetMessageKind(treasure->itemKind, treasure->itemId, 1);
        else
            res = Treasure_GetMessageKind(treasure->itemKind, treasure->itemId, 0);
    }
    FieldObj *fo = obj->fieldObj;
    if (FieldObj_IsRareTreasure(fo)) {
        Flag_SetRareTreasure(treasure->flagId);
        Var_AddClamp(VAR_RARE_TREASURES, 1, 0, 9999999);
    } else {
        Flag_SetTreasure(treasure->flagId);
    }
    Treasure_SetTextVars(treasure->itemKind, treasure->itemId, treasure->amount);
    obj->fieldObj->flags |= 0x40020;
    AreaShape_Delete(obj);
    Actor *act = Actor_FindByKind(0);
    eq = Equip_Find(treasure->itemKind, treasure->itemId);
    if (!treasure->silent) {
        ItemParam *it = Item_Find(treasure->itemKind, treasure->itemId);
        int val = 0;
        if (((treasure->itemKind << 16) | treasure->itemId) == 0xC0005)
            res = 10;
        if (res != 2) {
            if (it)
                val = it->price;
            else if (eq)
                val = eq->price;
        } else {
            val = treasure->amount;
        }
        if (FieldObj_IsRareTreasure(fo) && eq)
            act->aiEvents |= 0x200000;
        else if (FieldObj_IsRareTreasure(fo))
            act->aiEvents |= 0x1000;
        else if (val < 100)
            act->aiEvents |= 0x100000;
        else if (((treasure->itemKind << 16) | treasure->itemId) == 0xC0005)
            act->aiEvents |= 0x2000000;
        else
            act->aiEvents |= 8;
        act->treasureCount++;
    }
    PlaySe(0x40);
    Var_AddClamp(VAR_TREASURES_OPENED, 1, 0, 9999999);
    return res;
}
