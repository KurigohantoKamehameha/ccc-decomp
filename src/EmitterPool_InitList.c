struct E { char p[0xFC]; };
struct G { struct E *arr; int n; int f8; int fC; };
extern struct G D_08AEFEC0;
void Emitter_Clear(struct E *);
char *EmitterPool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0xFC; D_08AEFEC0.arr = (struct E *)base; D_08AEFEC0.n = n; D_08AEFEC0.f8 = 0; D_08AEFEC0.fC = 0; for (i = 0; i < n; i++) Emitter_Clear(&D_08AEFEC0.arr[i]); return end; }
