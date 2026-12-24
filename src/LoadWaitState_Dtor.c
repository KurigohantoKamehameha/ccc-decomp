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
extern int LoadWaitState_vtable;
extern int FlowState_vtable;
int LoadWait_Destroy();
int LoadWait_Close();

void LoadWaitState_Dtor(undefined4 *param_1, uint param_2)

{
    undefined4 uVar1;

    if (param_1 != (undefined4 *)0x0) {
        *param_1 = &LoadWaitState_vtable;
        LoadWait_Close();
        LoadWait_Destroy();
        *param_1 = &FlowState_vtable;
        if ((param_2 & 1) != 0) {
            uVar1 = Heap_Get(3);
            Heap_FreeOrFail(uVar1, param_1);
        }
    }
    return;
}
