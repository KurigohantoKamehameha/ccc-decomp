struct E { int a; int b; char pad[0xE4 - 8]; };
struct Tb { int n; E *e; };
extern "C" Tb *g_ItemTable;
extern "C" E *Item_Find(int a, int b){ for (int i = 0; i < g_ItemTable->n; i++) { if (g_ItemTable->e[i].a == a && g_ItemTable->e[i].b == b) return &g_ItemTable->e[i]; } return 0; }
