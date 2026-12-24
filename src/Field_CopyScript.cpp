struct Script;
extern "C" {
int Field_GetScript(void);

void Field_CopyScript(Script *script)
{
    int iVar1;
    unsigned int uVar2;

    if ((((((unsigned int *)script) != (unsigned int *)0x0) && (iVar1 = Field_GetScript(), iVar1 != 0)) &&
            (*(int *)(iVar1 + 0x88) != 0)) &&
        (*(unsigned int *)(iVar1 + 0x4c) != 0)) {
        ((unsigned int *)script)[0x13] = *(unsigned int *)(iVar1 + 0x4c);
        ((unsigned int *)script)[0x12] = *(unsigned int *)(iVar1 + 0x48);
        ((unsigned int *)script)[0x22] = *(unsigned int *)(iVar1 + 0x88);
        uVar2 = *(unsigned int *)(iVar1 + 0x84);
        *((unsigned int *)script) = *((unsigned int *)script) | 0x60;
        ((unsigned int *)script)[0x21] = uVar2;
    }
    return;
}
}
