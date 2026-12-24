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
int BgField_AnimPartsBegin(int param_1);
int BgField_AnimPartsEnd(int param_1);

undefined4 BgField_HasAnimPart(int param_1, int param_2)

{
    int iVar1;
    int iVar2;

    if ((*(int *)(param_1 + 0x160) - *(int *)(param_1 + 0x15c)) / 0x260 != 0) {
        iVar1 = BgField_AnimPartsBegin(param_1);
        iVar2 = BgField_AnimPartsEnd(param_1);
        for (; iVar1 != iVar2; iVar1 = iVar1 + 0x260) {
            if ((iVar1 != 0) && (*(int *)(iVar1 + 4) == *(int *)(param_2 + 4))) {
                return 1;
            }
        }
    }
    return 0;
}
