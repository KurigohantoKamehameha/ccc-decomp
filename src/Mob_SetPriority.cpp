struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" void Mob_SetPriority(G* g, int v){ int i; for (i = 0; i < g->count; i++) g->items[i].f10 = v; }
