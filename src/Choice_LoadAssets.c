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
typedef unsigned short word;
typedef unsigned int dword;
extern int g_RootTask;
void Task_SetPriority(int param_1, int param_2);
void Task_SetEnabled(int param_1, undefined1 param_2);

void Choice_LoadAssets(int param_1)

{
    undefined4 uVar1;
    int iVar2;

    uVar1 = LayoutRes_Get(0x41, 1);
    iVar2 = Mob_CreateOrFail(1, uVar1, 0xffffffff, 0, 0);
    *(int *)(param_1 + 0x48) = iVar2;
    **(undefined4 **)(iVar2 + 0x1c) = 0x18;
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 4);
    Task_SetEnabled(param_1, 0);
    return;
}
