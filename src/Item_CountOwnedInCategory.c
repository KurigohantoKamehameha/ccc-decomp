#include "game/funcs.h"
typedef struct ItemEnt { int kind; int id; char p[0xE4 - 8]; } ItemEnt;
typedef struct EquipEnt { int kind; int id; char p[0xB8 - 8]; } EquipEnt;
typedef struct ItemTbl { int n; ItemEnt *e; } ItemTbl;
typedef struct EquipTbl { int n; EquipEnt *e; } EquipTbl;
typedef struct Inv { unsigned int flags; int count; } Inv;
typedef struct Save { char p[0xC4]; Inv inv[1]; } Save;
extern Save g_Save;
extern int UseScope_Matches(int, int);

int Item_CountOwnedInCategory(int cat)
{
    int n = Item_Count();
    int i, k = 0;
    for (i = 0; i < n; i++) {
        ItemEnt *e;
        if (g_Save.inv[i].count && (e = Item_GetByIndex(i)) && UseScope_Matches(cat, ((int *)e)[0x15])) k++;
    }
    return k;
}
