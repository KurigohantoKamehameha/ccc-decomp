#include "game/game_flow_funcs.h"

extern "C" char LoadWaitState_New[];

extern "C" void GameFlow_StartLoadWait(void)
{
    GameFlow_SetLoadState((ScreenState *)GameFlow_Get(), (int (*)(void))LoadWaitState_New);
}
