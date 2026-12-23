struct E { char pad[0x10]; int f10; char pad2[0x1CC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" int Mob_GetPartPriority(G* g, int i){ if (!g || !g->items || i < 0) return -1; return g->items[i].f10; }
