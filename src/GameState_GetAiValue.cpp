#include "game/save.h"

extern "C" int GameState_GetAiValue(void)
{
    return g_GameState.aiValue;
}
