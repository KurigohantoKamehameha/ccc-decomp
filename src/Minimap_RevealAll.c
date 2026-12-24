#include "game/funcs.h"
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
int Area_GetSaveIndex();

void Minimap_RevealAll(int param_1, undefined4 param_2)

{
    int p0;
    int iVar1;
    int iVar2;
    int p2;
    int p1;

    p0 = Area_GetSaveIndex(param_2);
    if ((p0 != -1) && (param_1 != 0)) {
        p1 = 0;
        iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
        if (p1 < iVar2) {
            iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
            do {
                p2 = 0;
                if (p2 < iVar1) {
                    do {
                        SaveBit_Set(p0, p1, p2);
                        p2 = p2 + 1;
                        iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
                    } while (p2 < iVar1);
                    iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
                }
                p1 = p1 + 1;
            } while (p1 < iVar2);
        }
    }
    return;
}
