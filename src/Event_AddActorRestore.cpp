#include "game/event_funcs.h"

extern "C" {
void Event_AddActorRestore(int param_1, int param_2, unsigned int param_3, unsigned int param_4)
{
    int iVar1;
    int new_var;
    int iVar2;
    int iVar3;
    iVar3 = *((int *)(param_1 + 0x80));
    iVar2 = 0;
    if (iVar3 < 10) {
        if (iVar2 < iVar3) {
            iVar1 = param_1;
            do {
                iVar2 = iVar2 + 1;
                if ((*((int *)(iVar1 + 8))) == param_2) {
                    return;
                }
                iVar1 = iVar1 + 0xc;
            } while (iVar2 < iVar3);
        }
        iVar2 = param_1 + (iVar3 * 0xc);
        *((int *)(iVar2 + 8)) = param_2;
        *((unsigned int *)(iVar2 + 0xc)) = param_3;
        new_var = iVar3 + 1;
        *((unsigned int *)(iVar2 + 0x10)) = param_4;
        *((int *)(param_1 + 0x80)) = new_var;
    }
    return;
}
}
