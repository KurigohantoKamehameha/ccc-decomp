#include "game/mode_select_funcs.h"

extern "C" int g_ModeSelect;

int ModeSelect_IsOpen(void)
{
    return g_ModeSelect != 0;
}
