#include "game/game_flow.h"
#include "game/game_flow_funcs.h"

void GameFlow_CloseLoadState(GameFlow *gameFlow)
{
    if (gameFlow->loadPhase == 0x3) {
        return;
    }
    if (gameFlow->loadPhase == 0x4) {
        return;
    }
    gameFlow->loadPhase = 0x3;
    return;
}
