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
int *EffectHeap_New(int param_1);
undefined1 *sceVfpuMemset(undefined1 *param_1, uint param_2, uint param_3);

void EffectList_Create(undefined4 *param_1, int param_2)

{
    undefined4 uVar1;

    uVar1 = EffectHeap_New(param_2 * 0x170);
    *param_1 = uVar1;
    sceVfpuMemset(uVar1, 0, param_2 * 0x170);
    param_1[1] = param_2;
    param_1[2] = 0;
    return;
}
