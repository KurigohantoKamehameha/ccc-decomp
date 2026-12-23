#include "game/field_obj.h"

struct TreasureEntry {
    short f00;
    short f02;
    int f04;
    int f08;
    int f0C;
    int f10;
};

struct ObjSub4 {
    char pad0[0x28];
    int f28;
};



struct Obj {
    int f00;
    ObjSub4 *f04;
    FieldObj *f08;
};

struct Actor {
    char pad0[0x4C];
    int f4C;
    char pad50[0x394];
    int f3E4;
};

struct Equip {
    char pad0[0x50];
    int f50;
};

struct Item {
    char pad0[0x5C];
    int f5C;
};

extern "C" {
extern TreasureEntry *g_TreasureTable;
extern void *g_Sound;
Obj *AreaShape_FindById(int);
void Money_Add(int);
int Inventory_Add(int, int, int);
int Treasure_GetMessageKind(int, int, int);
int FieldObj_IsRareTreasure(FieldObj *);
void Flag_SetRareTreasure(int);
void Flag_SetTreasure(int);
void Var_AddClamp(int, int, int, int);
void Treasure_SetTextVars(int, int, int);
void AreaShape_Delete(Obj *);
Actor *Actor_FindByKind(int);
Equip *Equip_Find(int, int);
Item *Item_Find(int, int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
}

inline void PlaySe(int id, bool flag = false) {
    Sound_PlaySeIndex(g_Sound, id, flag, 0, 0x7F, 0x40);
}

extern "C" int Treasure_Open(int unused, int a1) {
    Equip *eq = 0;
    TreasureEntry *tbl = g_TreasureTable;
    Obj *obj = AreaShape_FindById(a1);
    if (!tbl) return 0;
    int idx = obj->f04->f28 >> 16;
    if (idx == -1) return 0;
    TreasureEntry *e = &tbl[idx];
    if (!e->f04) return 0;
    int res;
    if (e->f08 == -1 && e->f0C == -1) {
        Money_Add(e->f10);
        res = 2;
    } else {
        int r = Inventory_Add(e->f08, e->f0C, e->f10);
        if (r == 2) res = Treasure_GetMessageKind(e->f08, e->f0C, 1);
        else res = Treasure_GetMessageKind(e->f08, e->f0C, 0);
    }
    FieldObj *fo = obj->f08;
    if (FieldObj_IsRareTreasure(fo)) {
        Flag_SetRareTreasure(e->f02);
        Var_AddClamp(0x4F, 1, 0, 9999999);
    } else {
        Flag_SetTreasure(e->f02);
    }
    Treasure_SetTextVars(e->f08, e->f0C, e->f10);
    obj->f08->flags |= 0x40020;
    AreaShape_Delete(obj);
    Actor *act = Actor_FindByKind(0);
    eq = Equip_Find(e->f08, e->f0C);
    if (!e->f00) {
        Item *it = Item_Find(e->f08, e->f0C);
        int val = 0;
        if (((e->f08 << 16) | e->f0C) == 0xC0005) res = 10;
        if (res != 2) {
            if (it) val = it->f5C;
            else if (eq) val = eq->f50;
        } else {
            val = e->f10;
        }
        if (FieldObj_IsRareTreasure(fo) && eq) act->f4C |= 0x200000;
        else if (FieldObj_IsRareTreasure(fo)) act->f4C |= 0x1000;
        else if (val < 100) act->f4C |= 0x100000;
        else if (((e->f08 << 16) | e->f0C) == 0xC0005) act->f4C |= 0x2000000;
        else act->f4C |= 8;
        act->f3E4++;
    }
    PlaySe(0x40);
    Var_AddClamp(0x2C, 1, 0, 9999999);
    return res;
}
