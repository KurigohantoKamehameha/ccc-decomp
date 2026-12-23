#include "game/effect_pack.h"

extern "C" {

typedef struct Mgr { EffectPack *slots; int cap; int count; } Mgr;
extern Mgr D_08A2B500;
int EffectSystem_IsBattle(void);
int EffectPack_Load(EffectPack *, int, int, int, int);
static inline int Start(EffectPack *s, int t, int a, int b, int c) { int r = EffectPack_Load(s, a, b, t, c); return r; }
int EffectPackPool_Load(int a, int b, int c) {
    int t = 0; int i;
    if (D_08A2B500.count < D_08A2B500.cap) {
        t = EffectSystem_IsBattle();
        for (i = 0; i < D_08A2B500.cap; i++) {
            EffectPack *s = &D_08A2B500.slots[i];
            if (s->id) continue;
            if (Start(s, t, a, b, c)) { D_08A2B500.count++; return 1; }
            return 0;
        }
    }
    return 0;
}
}
