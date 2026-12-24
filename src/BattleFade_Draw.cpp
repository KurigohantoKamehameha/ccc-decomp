#include "game/battle_fade.h"

extern "C" {
void BattleHud_FillRect(int, int, int, int, float, float, float, float);

void BattleFade_Draw(BattleFade *fade)
{
    if (fade->length >= 0)
        BattleHud_FillRect(fade->color, fade->blend, 0, 0xD, 0.0f, 0.0f, 480.0f, 272.0f);
}
}
