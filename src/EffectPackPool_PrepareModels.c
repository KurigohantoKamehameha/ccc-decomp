struct E { int f0; char p[0x20]; };
struct G { struct E *arr; int n; };
extern struct G D_08A2B500;
void EffectPack_PrepareModels(struct E *);
void EffectPackPool_PrepareModels(void){ int i; for (i = 0; i < D_08A2B500.n; i++) { struct E *e = &D_08A2B500.arr[i]; if (e->f0) EffectPack_PrepareModels(e); } }
