#include "game/libc_funcs.h"
#include "game/model_funcs.h"

extern "C" {
char *Model_FindMesh(int param_1, char *param_2)
{
    int iVar1;
    char *__s1;
    int iVar2;
    int iVar3;

    iVar1 = *(int *)(param_1 + 4);
    if (iVar1 != 0) {
        iVar3 = 0;
        iVar2 = 0;
        if (iVar3 < *(int *)(iVar1 + 0x18)) {
            do {
                __s1 = (char *)(*(int *)(iVar1 + 0x1c) + iVar2);
                iVar1 = strcmp(__s1, param_2);
                if (iVar1 == 0) {
                    return __s1;
                }
                iVar1 = *(int *)(param_1 + 4);
                iVar3 = iVar3 + 1;
                iVar2 = iVar2 + 0x38;
            } while (iVar3 < *(int *)(iVar1 + 0x18));
        }
    }
    return (char *)0x0;
}
}
