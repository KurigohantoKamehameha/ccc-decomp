#include "game/funcs.h"

struct T {
    char b[944];
};
extern "C" struct T *g_BattleEffectLoader;
extern "C" void BattleEffect_Ctor(struct T *, int);

extern "C" bool BattleEffect_Open(int config)
{
    if (!g_BattleEffectLoader) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(944);
        if (p) {
            BattleEffect_Ctor(p, config);
            r = p;
        }
        g_BattleEffectLoader = r;
    }
    return g_BattleEffectLoader != 0;
}
