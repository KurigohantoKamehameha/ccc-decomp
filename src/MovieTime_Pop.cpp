extern "C" {
int MovieTime_Pop(int param_1, unsigned int *param_2)

{
    *param_2 = *(unsigned int *)(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x10) * 4);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
    *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) + 1) % *(int *)(param_1 + 0x18);
    int r = 0;
    return r;
}
}
