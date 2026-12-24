#include "game/funcs.h"
#include "game/protos.h"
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
extern char D_08A20250[1];
extern char D_08A2026C[1];
int sprintf();

void Field_ReleaseResidentPak(void)

{
    int iVar1;
    undefined1 auStack_110[256];

    iVar1 = BgField_Get();
    if (iVar1 != 0) {
        if (*(int *)(iVar1 + 0x1ac) == 1) {
            sprintf(auStack_110, D_08A20250);
        } else {
            sprintf(auStack_110, D_08A2026C);
        }
        Pak_ReleaseByName(auStack_110);
        Pak_Release(auStack_110);
    }
    return;
}
