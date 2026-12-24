#include "game/game_flow_funcs.h"
#include "game/game_over_funcs.h"

void GameOver_Update(void)
{
    int r0 = GameOver_IsDone();
    if (r0 == 0) {
        return;
    }
    int r1 = (int)GameFlow_Get();
    GameFlow_RequestNext((GameFlow *)r1);
    return;
}
