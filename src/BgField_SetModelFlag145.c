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
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;

void BgField_SetModelFlag145(int param_1, int param_2, unsigned char param_3)

{
    uint *puVar1;

    puVar1 = (uint *)(*(int *)(param_1 + 8) + param_2 * 0x6c0);
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 1) != 0)) {
        *(bool *)((int)puVar1 + 0x155) = param_3 != '\0';
    }
    return;
}
