#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/save.h"

extern "C" {

void Checkpoint_Store(void)
{
    memcpy(&g_Checkpoint, (((char *)&g_Save)) + 0x5C, 0x339D8);
}
}
