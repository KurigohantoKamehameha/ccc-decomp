extern "C" {
void Model_GetWorldMatrixById(int param_1, unsigned int param_2, unsigned int param_3);
unsigned int *sceVfpuMemcpy(unsigned int *param_1, unsigned int *param_2, unsigned int param_3);

unsigned int Bone_GetPosition(unsigned int *param_1, unsigned int param_2, unsigned int param_3, int arg3)
{
    unsigned char auStack_50[48];
    unsigned char auStack_20[16];

    Model_GetWorldMatrixById(*param_1, param_3, (unsigned int)auStack_50);
    sceVfpuMemcpy((unsigned int *)param_2, (unsigned int *)auStack_20, 0xc);
    return param_2;
}
}
