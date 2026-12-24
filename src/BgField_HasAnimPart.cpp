extern "C" {
int BgField_AnimPartsBegin(int param_1);
int BgField_AnimPartsEnd(int param_1);

unsigned int BgField_HasAnimPart(int param_1, int param_2)

{
    int iVar1;
    int iVar2;

    if ((*(int *)(param_1 + 0x160) - *(int *)(param_1 + 0x15c)) / 0x260 != 0) {
        iVar1 = BgField_AnimPartsBegin(param_1);
        iVar2 = BgField_AnimPartsEnd(param_1);
        for (; iVar1 != iVar2; iVar1 = iVar1 + 0x260) {
            if ((iVar1 != 0) && (*(int *)(iVar1 + 4) == *(int *)(param_2 + 4))) {
                return 1;
            }
        }
    }
    return 0;
}
}
