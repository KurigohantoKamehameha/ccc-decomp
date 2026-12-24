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
extern int g_RootTask;
extern int EventModel_vtable;
undefined4 *memset(undefined4 *param_1, undefined1 param_2, uint param_3);

int EventModel_Ctor(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5)

{
    Task_Ctor(param_1, 0);
    *(undefined **)(param_1 + 0x44) = &EventModel_vtable;
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x4c) = 0;
    *(undefined4 *)(param_1 + 0x50) = param_2;
    *(undefined4 *)(param_1 + 0x54) = param_3;
    *(undefined4 *)(param_1 + 0x58) = param_4;
    *(undefined4 *)(param_1 + 0x68) = param_5;
    memset(param_1 + 0x6c, 0, 0xff);
    Task_AddChild(g_RootTask, param_1);
    return param_1;
}
