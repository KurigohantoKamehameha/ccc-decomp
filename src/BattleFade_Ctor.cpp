#include "game/battle_fade.h"
#include "game/battle_fade_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_BattleFadeEffect;

void *BattleFade_Ctor(BattleFade *fade)
{
    fade->length = -1;
    fade->time = 0;
    fade->from = 0;
    fade->to = 0;
    fade->color = 0;
    g_BattleFadeEffect = fade;
    return fade;
}

#ifdef __cplusplus
}
#endif
