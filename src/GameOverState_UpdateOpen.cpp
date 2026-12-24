#include "game/game_over_funcs.h"
#include "game/game_over_state_funcs.h"

int GameOverState_UpdateOpen(int a, int b, int c, int d)
{
    if (GameOver_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}
