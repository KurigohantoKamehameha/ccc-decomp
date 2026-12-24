extern "C" {
typedef struct EquipEnt { int kind; int id; char p[0xB8 - 8]; } EquipEnt;
typedef struct EquipTbl { int n; EquipEnt *e; } EquipTbl;
typedef struct Inv { unsigned int flags; int count; } Inv;
typedef struct Save { char p[0xC4]; Inv inv[1]; } Save;
extern int Item_GetIconKind(void);

int Item_GetIconImage(void)
{
    int r = -1;
    switch (Item_GetIconKind()) {
    case 1: r = 0x1340006; break;
    case 2: r = 0x1340005; break;
    case 3: r = 0x1340008; break;
    case 4: r = 0x1340007; break;
    case 5: r = 0x1340009; break;
    }
    return r;
}

}
