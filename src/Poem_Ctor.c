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
extern int Poem_vtable;
extern int Poem_ifaceVtable;
int FadeRect_Ctor();
int Poem_LoadAssets();
int Event_SetCurrentBusy();

int Poem_Ctor(int param_1, undefined4 param_2)

{
    int iVar1;
    uint uVar2;

    Task_Ctor(param_1, 0);
    *(undefined **)(param_1 + 0x44) = &Poem_vtable;
    *(undefined **)(param_1 + 0x48) = &Poem_ifaceVtable;
    Layout_Init(param_1 + 0x50);
    Layout_Init(param_1 + 0xb0);
    FadeRect_Ctor(param_1 + 0x110, 0xff000000, 1, 0, 0);
    *(undefined4 *)(param_1 + 0x140) = 0;
    *(undefined4 *)(param_1 + 0x144) = param_2;
    *(undefined4 *)(param_1 + 0x150) = 0;
    *(undefined4 *)(param_1 + 0x158) = 0;
    *(undefined4 *)(param_1 + 0x15c) = 0;
    *(undefined4 *)(param_1 + 0x160) = 0;
    *(undefined4 *)(param_1 + 0x164) = 0xffffffff;
    *(undefined1 *)(param_1 + 0x168) = 0;
    *(undefined1 *)(param_1 + 0x169) = 0;
    Event_SetCurrentBusy();
    uVar2 = 0;
    iVar1 = param_1;
    do {
        *(undefined4 *)(iVar1 + 0x148) = 0;
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 4;
    } while (uVar2 < 2);
    Poem_LoadAssets(param_1);
    return param_1;
}
