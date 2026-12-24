#include "game/battle_fade_funcs.h"
#include "game/mem_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_BattleFadeEffect;

void BattleFade_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        g_BattleFadeEffect = 0;
        if (arg1 & 1) {
            Mem_Free((void *)arg0);
        }
    }
}

#ifdef __cplusplus
}
#endif
