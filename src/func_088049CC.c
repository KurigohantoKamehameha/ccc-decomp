typedef struct ItemEnt { int kind; int id; char p[0xE4 - 8]; } ItemEnt;
typedef struct EquipEnt { int kind; int id; char p[0xB8 - 8]; } EquipEnt;
typedef struct ItemTbl { int n; ItemEnt *e; } ItemTbl;
typedef struct EquipTbl { int n; EquipEnt *e; } EquipTbl;
typedef struct Inv { unsigned int flags; int count; } Inv;
typedef struct Save { char p[0xC4]; Inv inv[1]; } Save;
extern Save D_08AF5E18;
extern int Item_Count(void);
extern ItemEnt *Item_GetByIndex(int);
extern int func_08826834(int, int);

int func_088049CC(int cat)
{
    int n = Item_Count();
    int i, k = 0;
    for (i = 0; i < n; i++) {
        ItemEnt *e;
        if (D_08AF5E18.inv[i].count && (e = Item_GetByIndex(i)) && func_08826834(cat, ((int *)e)[0x15])) k++;
    }
    return k;
}
