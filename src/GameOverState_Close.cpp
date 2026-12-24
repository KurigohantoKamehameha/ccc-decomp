#include "game/game_over_state_funcs.h"

extern "C" int GameOver_Close(int, int, int, int);

void GameOverState_Close(int a, int b, int c, int d)
{
    GameOver_Close(a, b, c, d);
}
