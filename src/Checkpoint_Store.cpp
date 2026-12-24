#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Store(void)
{
    memcpy(&g_Checkpoint, (&g_Save) + 0x5C, (unsigned int)&D_339D8);
}
}
