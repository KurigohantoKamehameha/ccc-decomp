#include "game/item_param_funcs.h"

struct ItemEnt {
    int kind, id;
    char p[0xE4 - 8];
};

struct EquipEnt {
    int kind, id;
    char p[0xB8 - 8];
};

template <class T> struct Tbl {
    int n;
    T *e;

    T *Find(int kind, int id)
    {
        for (int i = 0; i < n; i++) {
            T *t = &e[i];
            if (t->kind == kind && t->id == id)
                return t;
        }
        return 0;
    }
};

extern "C" Tbl<ItemEnt> *g_ItemTable;
extern "C" Tbl<EquipEnt> *g_EquipTable;

char *ItemParam_FindData(int kind, int id)
{
    for (int i = 0; i < g_ItemTable->n; i++)
        if (g_ItemTable->e[i].kind == kind && g_ItemTable->e[i].id == id)
            return g_ItemTable->e[i].p;
    for (int i = 0; i < g_EquipTable->n; i++)
        if (g_EquipTable->e[i].kind == kind && g_EquipTable->e[i].id == id)
            return g_EquipTable->e[i].p;
    return 0;
}
