#include "game/game_flow.h"

extern "C" void GameFlow_RequestNext(GameFlow *p0)
{
    if (p0->phase == 0x3) {
        return;
    }
    if (p0->phase == 0x4) {
        return;
    }
    p0->phase = 0x3;
    return;
}
