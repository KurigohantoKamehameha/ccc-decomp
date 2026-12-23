#include "game/effect_pack.h"

struct G { struct EffectPack *arr; int n; int f8; };
extern struct G g_EffectPackPool;
void EffectPack_Clear(struct EffectPack *);
char *EffectPackPool_Init(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x24; g_EffectPackPool.arr = (struct EffectPack *)base; g_EffectPackPool.n = n; g_EffectPackPool.f8 = 0; for (i = 0; i < n; i++) EffectPack_Clear(&g_EffectPackPool.arr[i]); return end; }
