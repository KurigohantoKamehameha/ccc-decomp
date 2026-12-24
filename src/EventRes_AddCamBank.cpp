extern "C" {
typedef unsigned int undefined4;
int CamBank_Load(...);

void EventRes_AddCamBank(int param_1, int param_2, undefined4 param_3)
{
    void *pvVar1;
    int iVar2;
    int iVar3;
    if ((*((int *)(param_1 + 0x2cec))) < 10) {
        iVar2 = 0;
        iVar3 = param_1;
        do {
            iVar2 = iVar2 + 1;
            if ((*((int *)(iVar3 + 0x2b40))) == 0) {
                pvVar1 = (void *)CamBank_Load(param_2);
                *((void **)(iVar3 + 0x2b40)) = pvVar1;
                if (pvVar1 == ((void *)0x0)) {
                    return;
                }
                iVar2 = *((int *)(param_1 + 0x2cec));
                *((undefined4 *)(iVar3 + 0x2b44)) = param_3;
                *((int *)(param_1 + 0x2cec)) = iVar2 + 1;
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
