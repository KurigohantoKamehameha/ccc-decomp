#include "game/save.h"

extern "C" void GameState_SetAiValue(int p0)
{
    g_GameState.aiValue = p0;
}
