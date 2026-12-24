#include "game/cam_bank_funcs.h"
#include "game/event_res_funcs.h"

extern "C" {
void EventRes_AddCamBank(EventRes *eventRes, int param_2, unsigned int param_3)
{
    void *pvVar1;
    int iVar2;
    int iVar3;
    if ((*((int *)(((int)eventRes) + 0x2cec))) < 10) {
        iVar2 = 0;
        iVar3 = (int)eventRes;
        do {
            iVar2 = iVar2 + 1;
            if ((*((int *)(iVar3 + 0x2b40))) == 0) {
                pvVar1 = (void *)CamBank_Load(param_2);
                *((void **)(iVar3 + 0x2b40)) = pvVar1;
                if (pvVar1 == (void *)0x0) {
                    return;
                }
                iVar2 = *((int *)(((int)eventRes) + 0x2cec));
                *((unsigned int *)(iVar3 + 0x2b44)) = param_3;
                *((int *)(((int)eventRes) + 0x2cec)) = iVar2 + 1;
                if ((param_2 && param_2) && param_2) {
                }
                return;
            }
            iVar3 = iVar3 + 8;
        } while (iVar2 < 10);
    }
    return;
}
}
