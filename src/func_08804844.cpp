extern "C" {
typedef struct ItemEnt { int kind; int id; char p[0xE4 - 8]; } ItemEnt;
typedef struct EquipEnt { int kind; int id; char p[0xB8 - 8]; } EquipEnt;
typedef struct ItemTbl { int n; ItemEnt *e; } ItemTbl;
typedef struct EquipTbl { int n; EquipEnt *e; } EquipTbl;
typedef struct Inv { unsigned int flags; int count; } Inv;
typedef struct Save { char p[0xC4]; Inv inv[1]; } Save;
extern Save D_08AF5E18;
extern int ItemParam_IndexOf(int, int);

Inv *func_08804844(int kind, int id)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1) return &D_08AF5E18.inv[i];
    return 0;
}

}
