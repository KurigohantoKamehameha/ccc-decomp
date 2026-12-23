#include "game/effect_track.h"

struct G { struct EffectTrack *arr; int n; int f8; int fC; };
extern struct G g_EffectTrackPool;
void EffectTrack_Clear(struct EffectTrack *);
char *EffectTrackPool_InitList(char *base, int n){ int i; char *end; base = (char *)(((int)base + 0x1F) & ~0x1F); end = base + n * 0x4C; g_EffectTrackPool.arr = (struct EffectTrack *)base; g_EffectTrackPool.n = n; g_EffectTrackPool.f8 = 0; g_EffectTrackPool.fC = 0; for (i = 0; i < n; i++) EffectTrack_Clear(&g_EffectTrackPool.arr[i]); return end; }
