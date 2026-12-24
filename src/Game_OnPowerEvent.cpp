#include "game/battle_funcs.h"
#include "game/game_funcs.h"

extern "C" {
unsigned int Game_OnPowerEvent(unsigned int param_1, unsigned int param_2)
{
    if ((param_2 & 0x10000) != 0) {
        Battle_RequestSuspend();
    }
    if ((param_2 & 0x40000) != 0) {
        Battle_RequestResume();
    }
    return 0;
}
}
