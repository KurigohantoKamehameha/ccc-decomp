extern "C" {
typedef unsigned int uint;

void BgField_ShowModel(int param_1, int param_2)
{
    uint *puVar1;
    uint uVar2;
    puVar1 = (uint *)((*((int *)(param_1 + 8))) + (param_2 * 0x6c0));
    if ((puVar1 != ((uint *)0x0)) && (((*puVar1) & 0x20) != 0)) {
        uVar2 = (*puVar1) & 0xffffffdf;
        *puVar1 = uVar2;
        *puVar1 = uVar2;
        *puVar1 = (*puVar1) | 1;
    }
    return;
}
}
