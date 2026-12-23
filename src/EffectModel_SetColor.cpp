struct FU { unsigned f; char pad[0x1DC]; int v; };
struct FT { int x; struct FU *u; };
extern "C" void EffectModel_SetColor(struct FT *t, int v){ if (t) { struct FU *u = t->u; u->v = v; u->f |= 0x80; } }
