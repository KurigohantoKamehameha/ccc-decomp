#include "game/checkpoint_funcs.h"
#include "game/checkpoint_globals.h"
#include "game/day_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/var_funcs.h"

void Checkpoint_Create(int unused)
{
    int *checkpoint;
    Save_SetResumePoint(RESUME_AT_AREA, -1, -1);
    checkpoint = &g_Checkpoint;
    memcpy(checkpoint, (((unsigned char *)&g_Save)) + 0x5C, 0x339D8);
}

void Checkpoint_Load(void)
{
    int *checkpoint;
    checkpoint = &g_Checkpoint;
    memcpy((((unsigned char *)&g_Save)) + 0x5C, &g_Checkpoint, 0x339D8);
    Save_ApplyLoaded();
}

void Checkpoint_Store(void)
{
    memcpy(&g_Checkpoint, (((char *)&g_Save)) + 0x5C, 0x339D8);
}

void Checkpoint_Restore(void)
{
    memcpy(0x5C + (((unsigned char *)&g_Save)), &g_Checkpoint, 0x339D8);
}

void Checkpoint_CreateForRound(void)
{
    int result = Day_GetRound();
    g_Save.checkpointRound = result;
    Var_Set(0x32, 0);
    Var_Set(0x33, 0);
    Var_Set(0x34, 0);
    Var_Set(0x35, 0);
    if (g_Save.checkpointRound <= 0) {
        return;
    }
    Checkpoint_Create(g_Save.checkpointRound);
}
