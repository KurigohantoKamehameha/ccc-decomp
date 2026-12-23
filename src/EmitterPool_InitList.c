#include "game/emitter.h"

struct G { struct Emitter *arr; int n; int f8; int fC; };
extern struct G g_EmitterPool;
void Emitter_Clear(struct Emitter *);
char *EmitterPool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0xFC; g_EmitterPool.arr = (struct Emitter *)base; g_EmitterPool.n = n; g_EmitterPool.f8 = 0; g_EmitterPool.fC = 0; for (i = 0; i < n; i++) Emitter_Clear(&g_EmitterPool.arr[i]); return end; }
