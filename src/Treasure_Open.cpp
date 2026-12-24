#include "game/field_obj.h"
#include "game/item_param.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/equip_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/money_funcs.h"
#include "game/sound_funcs.h"
#include "game/treasure_funcs.h"
#include "game/var_funcs.h"
#include "game/sound_globals.h"
#include "game/treasure_globals.h"
#include "game/story_vars.h"

struct TreasureEntry {
    short silent;
    short flagId;
    int valid;
    int itemKind;
    int itemId;
    int amount;
};

struct ObjSub4 {
    char pad0[0x28];
    int id;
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
    int idx = ((ObjSub4 *)obj->shape)->id >> 16;
    if (idx == -1)
        return 0;
    TreasureEntry *e = &tbl[idx];
    if (!e->valid)
        return 0;
    int res;
    if (e->itemKind == -1 && e->itemId == -1) {
        Money_Add(e->amount);
        res = 2;
    } else {
        int r = Inventory_Add(e->itemKind, e->itemId, e->amount);
        if (r == 2)
            res = Treasure_GetMessageKind(e->itemKind, e->itemId, 1);
        else
            res = Treasure_GetMessageKind(e->itemKind, e->itemId, 0);
    }
    FieldObj *fo = obj->fieldObj;
    if (FieldObj_IsRareTreasure((int)fo)) {
        Flag_SetRareTreasure(e->flagId);
        Var_AddClamp(VAR_RARE_TREASURES, 1, 0, 9999999);
    } else {
        Flag_SetTreasure(e->flagId);
    }
    Treasure_SetTextVars(e->itemKind, e->itemId, e->amount);
    obj->fieldObj->flags |= 0x40020;
    AreaShape_Delete(obj);
    Actor *act = Actor_FindByKind(0);
    eq = Equip_Find(e->itemKind, e->itemId);
    if (!e->silent) {
        ItemParam *it = Item_Find(e->itemKind, e->itemId);
        int val = 0;
        if (((e->itemKind << 16) | e->itemId) == 0xC0005)
            res = 10;
        if (res != 2) {
            if (it)
                val = it->price;
            else if (eq)
                val = eq->price;
        } else {
            val = e->amount;
        }
        if (FieldObj_IsRareTreasure((int)fo) && eq)
            act->aiEvents |= 0x200000;
        else if (FieldObj_IsRareTreasure((int)fo))
            act->aiEvents |= 0x1000;
        else if (val < 100)
            act->aiEvents |= 0x100000;
        else if (((e->itemKind << 16) | e->itemId) == 0xC0005)
            act->aiEvents |= 0x2000000;
        else
            act->aiEvents |= 8;
        act->treasureCount++;
    }
    PlaySe(0x40);
    Var_AddClamp(VAR_TREASURES_OPENED, 1, 0, 9999999);
    return res;
}
