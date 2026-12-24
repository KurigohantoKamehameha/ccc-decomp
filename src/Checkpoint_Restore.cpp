#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/save.h"

extern "C" {

void Checkpoint_Restore(void)
{
    memcpy(0x5C + (((unsigned char *)&g_Save)), &g_Checkpoint, 0x339D8);
}
}
