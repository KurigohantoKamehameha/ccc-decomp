#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"
#include "game/task_funcs.h"
#include "game/script_task_globals.h"

extern "C" {

void ScriptTask_Dtor(int param_1, unsigned int param_2)
{
    int iVar1;

    if (param_1 != 0) {
        iVar1 = param_1 + 0x130;
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&ScriptTask_vtable;
        if (*(int *)(param_1 + 0x48) != 0x100) {
            ListLink_Remove((ListLink *)iVar1);
        }
        if (iVar1 != 0) {
            ListLink_Dtor((ObjFileEntry *)iVar1, 0);
        }
        Script_Dtor(param_1 + 0x50, 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
