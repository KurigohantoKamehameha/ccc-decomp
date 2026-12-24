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
void Model_GetWorldMatrixById(int param_1, undefined4 param_2, undefined4 param_3);
undefined4 *sceVfpuMemcpy(undefined4 *param_1, undefined4 *param_2, uint param_3);

undefined4 Bone_GetPosition(undefined4 *param_1, undefined4 param_2, undefined4 param_3)

{
    undefined1 auStack_50[48];
    undefined1 auStack_20[16];

    Model_GetWorldMatrixById(*param_1, param_3, auStack_50);
    sceVfpuMemcpy(param_2, auStack_20, 0xc);
    return param_2;
}
