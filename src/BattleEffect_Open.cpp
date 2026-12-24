#include "game/battle_effect_funcs.h"
#include "game/mem_funcs.h"
#include "game/battle_effect_loader_globals.h"

bool BattleEffect_Open(int config)
{
    if (!g_BattleEffectLoader) {
        BattleEffectLoader *r = 0;
        BattleEffectLoader *p = (BattleEffectLoader *)Mem_New(944);
        if (p) {
            BattleEffect_Ctor((Owner *)p, (Config *)config);
            r = p;
        }
        g_BattleEffectLoader = r;
    }
    return g_BattleEffectLoader != 0;
}
