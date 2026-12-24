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
typedef unsigned short word;
typedef unsigned int dword;
undefined4 BustTex_FindIdByPath(undefined4 param_1);

void EventRes_AddTexture(int param_1, undefined4 param_2, undefined4 param_3)

{
    undefined4 uVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    if (*(int *)(param_1 + 0x2cd8) < 0xf) {
        iVar4 = 0;
        iVar3 = 0;
        iVar2 = param_1;
        do {
            iVar3 = iVar3 + 1;
            if (*(int *)(iVar2 + 0x20bc) < 0)
                break;
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + 8;
        } while (iVar3 < 0xf);
        uVar1 = BustTex_FindIdByPath(param_2);
        iVar2 = param_1 + iVar4 * 8;
        *(undefined4 *)(iVar2 + 0x20bc) = uVar1;
        *(undefined4 *)(iVar2 + 0x20c0) = param_3;
        TexBank_Load(param_2, uVar1, 0);
        *(int *)(param_1 + 0x2cd8) = *(int *)(param_1 + 0x2cd8) + 1;
    }
    return;
}
