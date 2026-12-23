#include "game/effect_pack.h"

struct G { struct EffectPack *arr; int n; };
extern struct G D_08A2B500;
void EffectPack_PrepareModels(struct EffectPack *);
void EffectPackPool_PrepareModels(void){ int i; for (i = 0; i < D_08A2B500.n; i++) { struct EffectPack *e = &D_08A2B500.arr[i]; if (e->id) EffectPack_PrepareModels(e); } }
