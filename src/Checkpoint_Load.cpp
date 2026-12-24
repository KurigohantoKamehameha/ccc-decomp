#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"

extern "C" {
extern unsigned char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Load(void)
{
    int *new_var;
    new_var = &g_Checkpoint;
    memcpy((&g_Save) + 0x5C, &g_Checkpoint, (unsigned int)&D_339D8);
    Save_ApplyLoaded();
}
}
