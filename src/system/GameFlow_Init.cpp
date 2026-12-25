#include "game/game_flow_funcs.h"

extern "C" void GameFlow_Init(void)
{
    GameFlow_SetState((int (*)(void))GameFlow_New);
    GameFlow_SetOnClose((GameFlow *)GameFlow_Get(), (int)GameFlow_InitOnCloseStub);
    GameFlow_SetOnOpened((GameFlow *)GameFlow_Get(), (int)GameFlow_InitOnOpenedStub);
}
