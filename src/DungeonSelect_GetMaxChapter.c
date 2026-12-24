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
int DungeonSelect_CountOpenFloors();
int DungeonSelect_GetFloor();

int DungeonSelect_GetMaxChapter(int param_1)

{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    iVar4 = -1;
    iVar1 = DungeonSelect_CountOpenFloors(param_1);
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            iVar2 = DungeonSelect_GetFloor(param_1, iVar3);
            if (iVar2 != 0) {
                if (iVar4 < *(int *)(iVar2 + 0x60)) {
                    iVar4 = *(int *)(iVar2 + 0x60);
                }
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return iVar4;
}
