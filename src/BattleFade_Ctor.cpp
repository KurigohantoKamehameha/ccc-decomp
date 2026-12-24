#include "game/battle_fade.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *BattleFade_Ctor(BattleFade *fade)
{
    fade->length = -1;
    fade->time = 0;
    fade->from = 0;
    fade->to = 0;
    fade->color = 0;
    g_BattleFadeEffect = (Effect *)fade;
    return fade;
}

#ifdef __cplusplus
}
#endif
