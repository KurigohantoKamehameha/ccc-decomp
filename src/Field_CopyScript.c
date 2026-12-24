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
int Field_GetScript(void);

void Field_CopyScript(uint *param_1)

{
    int iVar1;
    uint uVar2;

    if ((((param_1 != (uint *)0x0) && (iVar1 = Field_GetScript(), iVar1 != 0)) && (*(int *)(iVar1 + 0x88) != 0)) &&
        (*(uint *)(iVar1 + 0x4c) != 0)) {
        param_1[0x13] = *(uint *)(iVar1 + 0x4c);
        param_1[0x12] = *(uint *)(iVar1 + 0x48);
        param_1[0x22] = *(uint *)(iVar1 + 0x88);
        uVar2 = *(uint *)(iVar1 + 0x84);
        *param_1 = *param_1 | 0x60;
        param_1[0x21] = uVar2;
    }
    return;
}
