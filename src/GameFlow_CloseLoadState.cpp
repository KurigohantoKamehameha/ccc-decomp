#include "game/game_flow.h"

extern "C" void GameFlow_CloseLoadState(GameFlow *p0)
{
    if (p0->loadPhase == 0x3) {
        return;
    }
    if (p0->loadPhase == 0x4) {
        return;
    }
    p0->loadPhase = 0x3;
    return;
}
