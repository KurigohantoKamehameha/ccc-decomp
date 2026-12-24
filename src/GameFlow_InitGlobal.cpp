#include "game/game_flow_funcs.h"

extern "C" char g_GameFlow[1];
extern "C" char D_08A2B520[1];
extern "C" void __record_needed_destruction(void *);

void GameFlow_InitGlobal(void)
{
    GameFlow_Ctor((GameFlow *)g_GameFlow);
    __record_needed_destruction(D_08A2B520);
}
