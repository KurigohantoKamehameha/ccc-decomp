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
extern int D_089BD5D0;
extern int g_RootTask;
extern int PoemTask_vtable;
extern int PoemTask_ifaceVtable;
void Task_SetPriority(int param_1, int param_2);
undefined4 *PoemTaskState_Ctor(undefined4 *param_1);
void PoemTask_SetState(undefined4 param_1, undefined4 *param_2, undefined1 param_3);

int PoemTask_Ctor(int param_1)

{
    Task_Ctor(param_1, 0);
    *(undefined **)(param_1 + 0x44) = &PoemTask_vtable;
    *(undefined **)(param_1 + 0x48) = &PoemTask_ifaceVtable;
    Layout_Init(param_1 + 0x50);
    PoemTaskState_Ctor(param_1 + 0xb0);
    *(undefined4 *)(param_1 + 200) = 0;
    *(undefined1 *)(param_1 + 0xcc) = 0;
    *(undefined1 *)(param_1 + 0xcd) = 0;
    *(undefined4 *)(param_1 + 0xd0) = 0;
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    PoemTask_SetState(param_1 + 0xb0, &D_089BD5D0, 0);
    return param_1;
}
