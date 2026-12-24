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
extern int g_Sound;
int Inventory_Add();
int Treasure_SetTextVars();
int Treasure_GetMessageKind();

undefined4 Treasure_GiveItem(uint param_1, uint param_2, undefined4 param_3)

{
    int zv_ = 0;
    int iVar1;
    undefined4 uVar2;

    if ((param_1 & param_2) == 0xffffffff) {
        Money_Add(param_3);
        uVar2 = 2;
    } else {
        iVar1 = Inventory_Add(param_1, param_2, param_3);
        if (iVar1 == 2) {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 1);
        } else {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 0);
        }
    }
    Treasure_SetTextVars(param_1, param_2, param_3);
    Sound_PlaySeIndex(g_Sound, 0x17, zv_, 0, 0x7f, 0x40);
    return uVar2;
}
