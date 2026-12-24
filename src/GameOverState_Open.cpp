#include "game/game_over_funcs.h"
#include "game/game_over_state_funcs.h"

int GameOverState_Open(void)
{
    int r0 = GameOver_Create();
    if (r0 == 0) {
        return 0;
    }
    GameOver_Open();
    return 0x1;
}
