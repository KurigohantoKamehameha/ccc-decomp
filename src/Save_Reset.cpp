#include "game/config_funcs.h"
#include "game/level_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"
#include "game/var_funcs.h"
#include "game/save.h"
#include "game/story_vars.h"

extern "C" {

void Save_Reset(void)
{
    int new_var;
    memset(&g_Save, 0, 0x67410);
    Config_SetDefaults();
    *((int *)(((signed char *)(&g_Save)) + 0x7C)) = 1;
    *((int *)(((signed char *)(&g_Save)) + 0x6C)) = -1;
    *((int *)(((signed char *)(&g_Save)) + 8)) = -1;
    *((int *)(((signed char *)(&g_Save)) + 0x24)) = -1;
    *((int *)(((signed char *)(&g_Save)) + 0x10)) = 1;
    *((int *)(((signed char *)(&g_Save)) + 0x14)) = 1;
    *((int *)(((signed char *)(&g_Save)) + 0x18)) = 1;
    *((short *)(((signed char *)(&g_Save)) + 0x1C)) = 0;
    *((short *)(((signed char *)(&g_Save)) + 0x1E)) = 0;
    *((short *)(((signed char *)(&g_Save)) + 0x20)) = 0;
    *((short *)(((signed char *)(&g_Save)) + 0x22)) = 0;
    new_var = 1;
    *((int *)(((signed char *)(&g_Save)) + 0xCDC)) = 0;
    *((int *)(((signed char *)(&g_Save)) + 0xCE0)) = Level_GetNextExp(1);
    *((int *)(((signed char *)(&g_Save)) + 8)) = new_var;
    *((int *)(((signed char *)(&g_Save)) + 0xC)) = new_var;
    *((int *)(((signed char *)(&g_Save)) + 0x24)) = 0x11;
    *((int *)(((signed char *)(&g_Save)) + 0x28)) = new_var;
    *((int *)(((signed char *)(&g_Save)) + 0x38)) = 0x11;
    *((int *)(((signed char *)(&g_Save)) + 0x3C)) = new_var;
    Var_Set(VAR_PLAYER_OUTFIT, new_var);
    Var_Set(VAR_SERVANT_COSTUME, *((int *)(((signed char *)(&g_Save)) + 0x28)));
    Var_Set(VAR_SERVANT_ID, new_var = *((int *)(((signed char *)(&g_Save)) + 0x24)));
}
}
