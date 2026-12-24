#include "game/item_param_funcs.h"

extern "C" {
typedef struct ItemEnt {
    int kind;
    int id;
    char p[0xE4 - 8];
} ItemEnt;

typedef struct EquipEnt {
    int kind;
    int id;
    char p[0xB8 - 8];
} EquipEnt;

typedef struct ItemTbl {
    int n;
    ItemEnt *e;
} ItemTbl;

typedef struct EquipTbl {
    int n;
    EquipEnt *e;
} EquipTbl;

extern ItemTbl *g_ItemTable;
extern EquipTbl *g_EquipTable;

int ItemParam_IndexOf(int kind, int id)
{
    int idx = 0;
    {
        ItemTbl *t = g_ItemTable;
        int i;
        for (i = 0; i < t->n; i++) {
            if (t->e[i].kind == kind && t->e[i].id == id)
                return idx;
            idx++;
        }
    }
    {
        EquipTbl *t = g_EquipTable;
        int i;
        for (i = 0; i < t->n; i++) {
            if (t->e[i].kind == kind && t->e[i].id == id)
                return idx;
            idx++;
        }
    }
    return -1;
}
}
