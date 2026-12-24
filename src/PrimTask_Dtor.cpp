#include "game/mem_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/task_funcs.h"
#include "game/prim_task_globals.h"

extern "C" {

void PrimTask_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&D_08A2D4B0;
        *(unsigned char *)(param_1 + 0x34) = 1;
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
