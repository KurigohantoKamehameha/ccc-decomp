#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"

extern "C" {
struct Counter;

struct Pairs {
    const char *secondTens, *secondOnes;
    const char *firstTens, *firstOnes;
};

struct Labels {
    char pad00[0x4C];
    Pairs pairs;
};

static inline void Clamp(int &value, const int &low, const int &high)
{
    if (value < low)
        value = low;
    else if (high < value)
        value = high;
}

void BattleHud_SetResultLevels(BattleHud *counter, int first, int second)
{
    Clamp(first, 0, 99);
    Clamp(second, 0, 99);
    Pairs labels;
    labels.secondTens = ((Labels *)g_ResultPartNames)->pairs.secondTens;
    labels.secondOnes = ((Labels *)g_ResultPartNames)->pairs.secondOnes;
    labels.firstTens = ((Labels *)g_ResultPartNames)->pairs.firstTens;
    labels.firstOnes = ((Labels *)g_ResultPartNames)->pairs.firstOnes;
    BattleHud_SetTwoDigits((BattleHud *)((Counter *)counter), first, labels.firstTens, labels.firstOnes);
    BattleHud_SetTwoDigits((BattleHud *)((Counter *)counter), second, labels.secondTens, labels.secondOnes);
}
}
