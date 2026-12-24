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
extern int Backlog_vtable;
int ScrollBar_Dtor();
int Mob_Delete();

void Backlog_Dtor(int param_1, uint param_2)

{
    if (param_1 != 0) {
        *(undefined **)(param_1 + 0x44) = &Backlog_vtable;
        *(undefined1 *)(param_1 + 0x34) = 1;
        if (*(int *)(param_1 + 0x48) != 0) {
            Mob_Delete();
        }
        ScrollBar_Dtor(param_1 + 0x50, 2);
        Task_Dtor(param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free(param_1);
        }
    }
    return;
}
