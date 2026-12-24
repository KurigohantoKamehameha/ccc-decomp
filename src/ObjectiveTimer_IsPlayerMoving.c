#include "game/actor_funcs.h"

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
extern int g_GameState;

undefined4 ObjectiveTimer_IsPlayerMoving(void)

{
    int iVar1;

    iVar1 = Actor_FindByKind(0);
    if (((iVar1 == 0) || (g_GameState != 0)) || ((*(int *)(iVar1 + 0x2c) != 1 && (*(int *)(iVar1 + 0x2c) != 2)))) {
        return 0;
    }
    return 1;
}
