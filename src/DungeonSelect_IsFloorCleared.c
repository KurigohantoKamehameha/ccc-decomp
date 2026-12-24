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
int Flag_Get();
int DungeonSelect_GetFloor();

undefined4 DungeonSelect_IsFloorCleared(void)

{
    int iVar1;

    iVar1 = DungeonSelect_GetFloor();
    if (iVar1 != 0) {
        if (*(int *)(iVar1 + 0x80) < 0) {
            return 1;
        }
        iVar1 = Flag_Get();
        if (iVar1 != 0) {
            return 1;
        }
    }
    return 0;
}
