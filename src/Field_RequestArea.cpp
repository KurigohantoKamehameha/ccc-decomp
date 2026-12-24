#include "game/save.h"

extern "C" void Field_RequestArea(int p0, int p1)
{
    g_GameState.flags = (g_GameState.flags | 0x40000);
    g_GameState.nextArea = p0;
    g_GameState.entryPoint = p1;
}
