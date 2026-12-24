extern "C" {
int *EffectHeap_New(int param_1);
unsigned char *sceVfpuMemset(unsigned char *param_1, unsigned int param_2, unsigned int param_3);

void EffectList_Create(unsigned int *param_1, int param_2)

{
    unsigned int uVar1;

    uVar1 = (unsigned int)EffectHeap_New(param_2 * 0x170);
    *param_1 = uVar1;
    sceVfpuMemset((unsigned char *)uVar1, 0, param_2 * 0x170);
    param_1[1] = param_2;
    param_1[2] = 0;
    return;
}
}
