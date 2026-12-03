extern "C" {
typedef struct EquipEnt { int kind; int id; char p[0xB8 - 8]; } EquipEnt;
typedef struct EquipTbl { int n; EquipEnt *e; } EquipTbl;
typedef struct Inv { unsigned int flags; int count; } Inv;
typedef struct Save { char p[0xC4]; Inv inv[1]; } Save;
extern EquipTbl *g_EquipTable;
extern Save D_08AF5E18;
extern int Item_Count(void);
extern EquipEnt *Equip_GetByIndex(int);

int func_08804B88(void)
{
    int base = Item_Count();
    int end = base + g_EquipTable->n;
    int k = 0;
    int i;
    for (i = base; i < end; i++) {
        if (D_08AF5E18.inv[i].count && Equip_GetByIndex(i - base)) k++;
    }
    return k;
}

}
