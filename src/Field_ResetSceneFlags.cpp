#include "game/funcs.h"
extern "C" {

void GameState_SetAiValue(int);

void Field_ResetSceneFlags(void)
{
    int var_a0;
    int var_s0;
    GameState_SetAiValue(-1);
    var_s0 = 0x707;
    var_a0 = 0x707;
    do {
        var_a0 = var_s0;
        Flag_Set(var_a0, 0);
        var_s0 += 1;
    } while (var_s0 < 0x747);
}
}
