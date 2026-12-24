#include "game/bust_tex_funcs.h"
#include "game/event_res_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
void EventRes_AddTexture(EventRes *eventRes, unsigned int param_2, unsigned int param_3)
{
    unsigned int uVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    if (*(int *)(((int)eventRes) + 0x2cd8) < 0xf) {
        iVar4 = 0;
        iVar3 = 0;
        iVar2 = (int)eventRes;
        do {
            iVar3 = iVar3 + 1;
            if (*(int *)(iVar2 + 0x20bc) < 0)
                break;
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + 8;
        } while (iVar3 < 0xf);
        uVar1 = BustTex_FindIdByPath((const char *)param_2);
        iVar2 = ((int)eventRes) + iVar4 * 8;
        *(unsigned int *)(iVar2 + 0x20bc) = uVar1;
        *(unsigned int *)(iVar2 + 0x20c0) = param_3;
        TexBank_Load((char *)param_2, uVar1, 0);
        *(int *)(((int)eventRes) + 0x2cd8) = *(int *)(((int)eventRes) + 0x2cd8) + 1;
    }
    return;
}
}
