struct KE { int x; int k; int a; int b; };
extern "C" struct KE D_08B6CB00[1];
extern "C" struct KE *EffectSlots_Find(int k){ struct KE *e = D_08B6CB00; for (int i = 0; i < 36; i++, e++) { if (e->k == 0) continue; if (e->k == k) return e; } return 0; }
