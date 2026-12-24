#include "game/checkpoint_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/save.h"

extern "C" {

void Checkpoint_Create(int arg0)
{
    int *new_var;
    Save_SetResumePoint(0, -1, -1);
    new_var = &g_Checkpoint;
    memcpy(new_var, (((unsigned char *)&g_Save)) + 0x5C, 0x339D8);
}
}
