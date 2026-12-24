#include "game/backlog_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"
#include "game/backlog_globals.h"

int Mob_Delete();

void Backlog_Dtor(int param_1, unsigned int param_2)

{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = &Backlog_vtable;
        *(unsigned char *)(param_1 + 0x34) = 1;
        if (*(int *)(param_1 + 0x48) != 0) {
            Mob_Delete();
        }
        ScrollBar_Dtor(param_1 + 0x50, 2);
        Task_Dtor(param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free(param_1);
        }
    }
    return;
}
