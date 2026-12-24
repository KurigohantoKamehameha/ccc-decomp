#include "game/funcs.h"
#include "game/layout.h"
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
extern int DungeonMenu_vtable;
undefined4 Layout_Ctor(Layout *param_1);
int ScrollBar_Ctor(int param_1);

int DungeonMenu_Ctor(int param_1)

{
    Task_Ctor(param_1, 0);
    *(undefined **)(param_1 + 0x44) = &DungeonMenu_vtable;
    Layout_Ctor(param_1 + 0x50);
    ScrollBar_Ctor(param_1 + 0x100);
    *(undefined4 *)(param_1 + 0xb8) = 0;
    *(undefined4 *)(param_1 + 400) = 0xffffffff;
    *(undefined4 *)(param_1 + 0xb0) = 0;
    return param_1;
}
