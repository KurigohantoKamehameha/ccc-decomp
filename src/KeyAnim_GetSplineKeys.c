typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned short word;
typedef unsigned int dword;
int KeyAnim_GetKey(int param_1, uint param_2, int param_3);

void KeyAnim_GetSplineKeys(int param_1, undefined4 param_2, undefined1 param_3, undefined4 *param_4,
    undefined4 *param_5, undefined4 *param_6, undefined4 *param_7)

{
    undefined4 uVar1;

    uVar1 = KeyAnim_GetKey(param_2, param_3, *(byte *)(param_1 + 5) - 1);
    *param_4 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(undefined1 *)(param_1 + 5));
    *param_5 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(byte *)(param_1 + 5) + 1);
    *param_6 = uVar1;
    uVar1 = KeyAnim_GetKey(param_2, param_3, *(byte *)(param_1 + 5) + 2);
    *param_7 = uVar1;
    if (*(ushort *)*param_5 == 0) {
        *param_4 = (ushort *)*param_5;
    }
    if (*(ushort *)*param_6 == 0x4000) {
        uVar1 = *param_5;
        *param_6 = uVar1;
        *param_7 = uVar1;
        return;
    }
    if (*(ushort *)*param_7 == 0x4000) {
        *param_7 = (ushort *)*param_6;
    }
    return;
}
