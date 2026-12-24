extern "C" {
int KeyAnim_GetKey(int param_1, unsigned int param_2, int param_3);

void KeyAnim_GetSplineKeys(int param_1, unsigned int param_2, unsigned char param_3, unsigned int *param_4,
    unsigned int *param_5, unsigned int *param_6, unsigned int *param_7)

{
    unsigned int uVar1;

    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) - 1);
    *param_4 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5));
    *param_5 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) + 1);
    *param_6 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(unsigned char *)(param_1 + 5) + 2);
    *param_7 = uVar1;
    if (*(unsigned short *)*param_5 == 0) {
        *param_4 = (unsigned int)((unsigned short *)*param_5);
    }
    if (*(unsigned short *)*param_6 == 0x4000) {
        uVar1 = *param_5;
        *param_6 = uVar1;
        *param_7 = uVar1;
        return;
    }
    if (*(unsigned short *)*param_7 == 0x4000) {
        *param_7 = (unsigned int)((unsigned short *)*param_6);
    }
    return;
}
}
