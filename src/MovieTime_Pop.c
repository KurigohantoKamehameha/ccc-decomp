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

int MovieTime_Pop(int param_1, undefined4 *param_2)

{
    *param_2 = *(undefined4 *)(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x10) * 4);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
    *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) + 1) % *(int *)(param_1 + 0x18);
    int r = 0;
    return r;
}
