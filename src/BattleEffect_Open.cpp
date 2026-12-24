#include "game/battle_effect_funcs.h"
#include "game/mem_funcs.h"

struct T {
    char b[944];
};
extern "C" struct T *g_BattleEffectLoader;

bool BattleEffect_Open(int config)
{
    if (!g_BattleEffectLoader) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(944);
        if (p) {
            BattleEffect_Ctor((Owner *)p, (Config *)config);
            r = p;
        }
        g_BattleEffectLoader = r;
    }
    return g_BattleEffectLoader != 0;
}
