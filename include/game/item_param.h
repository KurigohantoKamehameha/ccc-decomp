#ifndef GAME_ITEM_PARAM_H
#define GAME_ITEM_PARAM_H

#include "game/ref.h"


typedef struct ItemParam {
    int category;
    int id;
    char name[0x18];
    int targetKind;
    int target;
    char pad28[0x8];
    int effectOp;
    int value;
    char pad38[0x4];
    int effect1;
    int effect2;
    char pad44[0x10];
    int scope;
    int rank;
    int price;
    int sellPrice;
    char help[0x30];
    char help2[0x30];
    char padC4[0x20];
} ItemParam;

typedef struct EquipParam {
    int category;
    int id;
    char name[0x20];
    int skill1;
    int skill1Category;
    int skill1Item;
    int skill2;
    int skill2Category;
    int skill2Item;
    char pad40[0x4];
    int maxMp;
    int mpEffect;
    char pad4C[0x4];
    int price;
    int sellPrice;
    char help[0x30];
    char help2[0x30];
} EquipParam;

typedef struct ItemTable {
    int count;
    REF(ItemParam) items;
} ItemTable;

typedef struct EquipTable {
    int count;
    REF(EquipParam) items;
} EquipTable;

typedef struct EquipEntry {
    EquipParam param;
    int count;
} EquipEntry;

#endif
