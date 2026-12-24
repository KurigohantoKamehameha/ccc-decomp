#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"

extern "C" {
extern unsigned char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Create(int arg0)
{
    int *new_var;
    Save_SetResumePoint(0, -1, -1);
    new_var = &g_Checkpoint;
    memcpy(new_var, (&g_Save) + 0x5C, (unsigned int)&D_339D8);
}
}
