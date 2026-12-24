#include "game/bg_field_funcs.h"
#include "game/game_funcs.h"

int BgField_IsDrawStep(void)
{
    if (!Game_IsCatchUpStep())
        return 1;
    return 0;
}
