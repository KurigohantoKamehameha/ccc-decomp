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
int strcmp();

int MaterialAnim_FindTrack(int *param_1, char *param_2)

{
    int iVar1;
    int *piVar2;
    int iVar3;
    int iVar4;

    piVar2 = (int *)*param_1;
    if ((piVar2 == (int *)0x0) || (param_2 == (char *)0x0)) {
        return -1;
    }
    iVar4 = 0;
    if (iVar4 < *piVar2) {
        iVar3 = 0;
        do {
            iVar1 = strcmp((char *)(piVar2[5] + iVar3), param_2);
            if (iVar1 == 0) {
                return iVar4;
            }
            piVar2 = (int *)*param_1;
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + 0x30;
        } while (iVar4 < *piVar2);
    }
    return -1;
}
