struct E { char p[0x24]; };
struct G { struct E *arr; int n; int f8; };
extern struct G D_08A2B500;
void EffectPack_Clear(struct E *);
char *EffectPackPool_Init(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x24; D_08A2B500.arr = (struct E *)base; D_08A2B500.n = n; D_08A2B500.f8 = 0; for (i = 0; i < n; i++) EffectPack_Clear(&D_08A2B500.arr[i]); return end; }
