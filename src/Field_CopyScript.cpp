extern "C" {
int Field_GetScript(void);

void Field_CopyScript(unsigned int *param_1)

{
    int iVar1;
    unsigned int uVar2;

    if ((((param_1 != (unsigned int *)0x0) && (iVar1 = Field_GetScript(), iVar1 != 0)) &&
            (*(int *)(iVar1 + 0x88) != 0)) &&
        (*(unsigned int *)(iVar1 + 0x4c) != 0)) {
        param_1[0x13] = *(unsigned int *)(iVar1 + 0x4c);
        param_1[0x12] = *(unsigned int *)(iVar1 + 0x48);
        param_1[0x22] = *(unsigned int *)(iVar1 + 0x88);
        uVar2 = *(unsigned int *)(iVar1 + 0x84);
        *param_1 = *param_1 | 0x60;
        param_1[0x21] = uVar2;
    }
    return;
}
}
