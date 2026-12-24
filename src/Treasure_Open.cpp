#include "game/field_obj.h"
#include "game/item_param.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"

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

extern "C" {
extern TreasureEntry *g_TreasureTable;
extern void *g_Sound;
AreaShape *AreaShape_FindById(int);
void Money_Add(int);
int Inventory_Add(int, int, int);
int Treasure_GetMessageKind(int, int, int);
int FieldObj_IsRareTreasure(FieldObj *);
void Flag_SetRareTreasure(int);
void Flag_SetTreasure(int);
void Var_AddClamp(int, int, int, int);
void Treasure_SetTextVars(int, int, int);
void AreaShape_Delete(AreaShape *);
EquipParam *Equip_Find(int, int);
ItemParam *Item_Find(int, int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
}

inline void PlaySe(int id, bool flag = false)
{
    Sound_PlaySeIndex(g_Sound, id, flag, 0, 0x7F, 0x40);
}

extern "C" int Treasure_Open(int unused, int a1)
{
    EquipParam *eq = 0;
    TreasureEntry *tbl = g_TreasureTable;
    AreaShape *obj = AreaShape_FindById(a1);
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
    if (FieldObj_IsRareTreasure(fo)) {
        Flag_SetRareTreasure(e->flagId);
        Var_AddClamp(0x4F, 1, 0, 9999999);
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
        if (FieldObj_IsRareTreasure(fo) && eq)
            act->aiEvents |= 0x200000;
        else if (FieldObj_IsRareTreasure(fo))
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
    Var_AddClamp(0x2C, 1, 0, 9999999);
    return res;
}
