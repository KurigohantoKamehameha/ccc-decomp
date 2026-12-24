#include "game/battle_fade.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_hud_funcs.h"

extern "C" {
void BattleFade_Draw(BattleFade *fade)
{
    if (fade->length >= 0)
        BattleHud_FillRect(fade->color, fade->blend, 0, 0xD, 0.0f, 0.0f, 480.0f, 272.0f);
}
}
