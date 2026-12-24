#include "game/game_over_funcs.h"
#include "game/game_over_state_funcs.h"

int GameOverState_UpdateClose(void)
{
    int r0 = GameOver_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    GameOver_Destroy();
    return 0x1;
}
