#ifndef GAME_BATTLE_DIGITS_H
#define GAME_BATTLE_DIGITS_H

static inline int ClampDisplayValue(const int &value, const int &low, const int &high)
{
    return value < low ? low : (value > high ? high : value);
}

#endif
