#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/save.h"

extern "C" {

void Checkpoint_Load(void)
{
    int *new_var;
    new_var = &g_Checkpoint;
    memcpy((((unsigned char *)&g_Save)) + 0x5C, &g_Checkpoint, 0x339D8);
    Save_ApplyLoaded();
}
}
