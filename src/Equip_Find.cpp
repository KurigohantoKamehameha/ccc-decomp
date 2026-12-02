struct E { int a; int b; char pad[0xB8 - 8]; };
struct Tb { int n; E *e; };
extern "C" Tb *g_EquipTable;
extern "C" E *Equip_Find(int a, int b){ for (int i = 0; i < g_EquipTable->n; i++) { if (g_EquipTable->e[i].a == a && g_EquipTable->e[i].b == b) return &g_EquipTable->e[i]; } return 0; }
