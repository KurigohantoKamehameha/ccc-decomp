extern "C" {
typedef unsigned int undefined4;
typedef unsigned int uint;
int AreaShape_FindById();

void AreaShape_SetActive(undefined4 param_1, int param_2)
{
    uint *puVar1;
    uint uVar2;
    puVar1 = (uint *)AreaShape_FindById();
    if (puVar1 != ((uint *)0x0)) {
        if (!(param_2 == 0)) {
            uVar2 = (*puVar1) & 0xfffffffe;
        } else {
            uVar2 = (*puVar1) | 1;
        }
        *puVar1 = uVar2;
    }
    return;
}
}
