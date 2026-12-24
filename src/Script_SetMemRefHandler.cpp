#include "game/script_funcs.h"

extern "C" int g_ScriptMemRefHandler;

void Script_SetMemRefHandler(int x)
{
    g_ScriptMemRefHandler = x;
}
