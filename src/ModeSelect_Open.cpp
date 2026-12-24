#include "game/mem_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/mode_select_globals.h"

void ModeSelect_Open(void)
{
    if (g_ModeSelect != 0) {
        return;
    }
    int result = (int)Mem_New(0x200);
    if (result == 0) {
        return;
    }
    ModeSelect_Ctor(result);
}
