#ifndef GAME_BATTLE_DIGITS_H
#define GAME_BATTLE_DIGITS_H

static inline int ClampDisplayValue(const int &value, const int &low, const int &high)
{
    return value < low ? low : (value > high ? high : value);
}

extern "C" int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle,
                             unsigned color, int a, int b, int id, int layer, int priority,
                             unsigned char right, unsigned char down);

#endif
