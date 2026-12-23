#include "game/effect_pack.h"

extern "C" {

typedef struct Mgr { EffectPack *slots; int cap; int count; } Mgr;
extern Mgr g_EffectPackPool;
int EffectSystem_IsBattle(void);
int EffectPack_Load(EffectPack *, int, int, int, int);
static inline int Start(EffectPack *s, int t, int a, int b, int c) { int r = EffectPack_Load(s, a, b, t, c); return r; }
int EffectPackPool_Load(int a, int b, int c) {
    int t = 0; int i;
    if (g_EffectPackPool.count < g_EffectPackPool.cap) {
        t = EffectSystem_IsBattle();
        for (i = 0; i < g_EffectPackPool.cap; i++) {
            EffectPack *s = &g_EffectPackPool.slots[i];
            if (s->id) continue;
            if (Start(s, t, a, b, c)) { g_EffectPackPool.count++; return 1; }
            return 0;
        }
    }
    return 0;
}
}
