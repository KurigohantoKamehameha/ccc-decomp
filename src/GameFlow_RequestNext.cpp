#include "game/game_flow.h"
#include "game/game_flow_funcs.h"

void GameFlow_RequestNext(GameFlow *gameFlow)
{
    if (gameFlow->phase == 0x3) {
        return;
    }
    if (gameFlow->phase == 0x4) {
        return;
    }
    gameFlow->phase = 0x3;
    return;
}
