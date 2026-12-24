#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/checkpoint_globals.h"

extern "C" {
extern unsigned char g_Save;

void Checkpoint_Restore(void)
{
    memcpy(0x5C + (&g_Save), &g_Checkpoint, 0x339D8);
}
}
