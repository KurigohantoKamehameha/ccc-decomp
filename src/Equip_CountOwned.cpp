#include "game/equip_funcs.h"
#include "game/item_funcs.h"

extern "C" {
typedef struct EquipEnt {
    int kind;
    int id;
    char p[0xB8 - 8];
} EquipEnt;

typedef struct EquipTbl {
    int n;
    EquipEnt *e;
} EquipTbl;

typedef struct Inv {
    unsigned int flags;
    int count;
} Inv;

typedef struct Save {
    char p[0xC4];
    Inv inv[1];
} Save;

extern EquipTbl *g_EquipTable;
extern Save g_Save;

int Equip_CountOwned(void)
{
    int base = Item_Count();
    int end = base + g_EquipTable->n;
    int k = 0;
    int i;
    for (i = base; i < end; i++) {
        if (g_Save.inv[i].count && Equip_GetByIndex(i - base))
            k++;
    }
    return k;
}
}
