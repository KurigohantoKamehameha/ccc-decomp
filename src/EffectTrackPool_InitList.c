struct E { char p[0x4C]; };
struct G { struct E *arr; int n; int f8; int fC; };
extern struct G D_08AF0CA8;
void EffectTrack_Clear(struct E *);
char *EffectTrackPool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x4C; D_08AF0CA8.arr = (struct E *)base; D_08AF0CA8.n = n; D_08AF0CA8.f8 = 0; D_08AF0CA8.fC = 0; for (i = 0; i < n; i++) EffectTrack_Clear(&D_08AF0CA8.arr[i]); return end; }
