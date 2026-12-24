#include "game/save_data_funcs.h"

extern "C" {
void SaveData_FormatSfo(int *param_1, int param_2)
{
    int iVar1;
    unsigned char auStack_10[4];

    iVar1 = *param_1;
    SaveData_FormatTitle((unsigned int)auStack_10, (char *)(param_2 + 0x100), (void *)(iVar1 + 8));
    SaveData_FormatDetail(auStack_10, (char *)(param_2 + 0x180), (Save *)(unsigned int *)(iVar1 + 8));
    return;
}
}
