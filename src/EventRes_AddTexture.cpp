#include "game/funcs.h"

extern "C" {
unsigned int BustTex_FindIdByPath(unsigned int param_1);

void EventRes_AddTexture(int param_1, unsigned int param_2, unsigned int param_3)

{
    unsigned int uVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    if (*(int *)(param_1 + 0x2cd8) < 0xf) {
        iVar4 = 0;
        iVar3 = 0;
        iVar2 = param_1;
        do {
            iVar3 = iVar3 + 1;
            if (*(int *)(iVar2 + 0x20bc) < 0)
                break;
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + 8;
        } while (iVar3 < 0xf);
        uVar1 = BustTex_FindIdByPath(param_2);
        iVar2 = param_1 + iVar4 * 8;
        *(unsigned int *)(iVar2 + 0x20bc) = uVar1;
        *(unsigned int *)(iVar2 + 0x20c0) = param_3;
        TexBank_Load((void *)param_2, uVar1, 0);
        *(int *)(param_1 + 0x2cd8) = *(int *)(param_1 + 0x2cd8) + 1;
    }
    return;
}
}
