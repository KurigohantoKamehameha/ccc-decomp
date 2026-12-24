#include "game/funcs.h"

extern "C" {
extern int ScriptTask_vtable;
int ListLink_Dtor(...);
int ListLink_Remove(...);
int Script_Dtor(...);

void ScriptTask_Dtor(int param_1, unsigned int param_2)

{
    int iVar1;

    if (param_1 != 0) {
        iVar1 = param_1 + 0x130;
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&ScriptTask_vtable;
        if (*(int *)(param_1 + 0x48) != 0x100) {
            ListLink_Remove(iVar1);
        }
        if (iVar1 != 0) {
            ListLink_Dtor(iVar1, 0);
        }
        Script_Dtor(param_1 + 0x50, 2);
        Task_Dtor((void *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}
}
