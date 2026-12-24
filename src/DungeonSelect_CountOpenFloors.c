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
int DungeonSelect_GetFloor();

int DungeonSelect_CountOpenFloors(int param_1)

{
    int iVar3;
    int iVar1;
    int iVar2;

    iVar3 = 0;
    iVar2 = 0;
    if (iVar2 < *(int *)(param_1 + 0x308)) {
        do {
            iVar1 = DungeonSelect_GetFloor(param_1, iVar2);
            if (iVar1 != 0) {
                iVar3 = iVar3 + 1;
            }
            iVar2 = iVar2 + 1;
        } while (iVar2 < *(int *)(param_1 + 0x308));
    }
    return iVar3;
}
