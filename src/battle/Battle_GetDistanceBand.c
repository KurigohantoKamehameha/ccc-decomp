#include "game/battle_funcs.h"

int Battle_GetDistanceBand(Battle *battle, float distance)
{
    float low = distance - 0.3f;
    if (low <= 2.0f || distance <= 2.0f)
        return 0;
    return (low <= 4.0f || distance + 0.3f <= 4.0f) ? 1 : 2;
}
