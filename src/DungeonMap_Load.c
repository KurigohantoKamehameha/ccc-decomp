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
int FileBuffer_Ctor();
int FileBuffer_Dtor();
int DungeonMap_Relocate();

void *DungeonMap_Load(void *param_1)

{
    void *pvVar1;
    undefined1 auStack_30[28];

    FileBuffer_Ctor(auStack_30);
    pvVar1 = File_Load(param_1, 0, (uint *)0x0, -1, (undefined *)0x0, 0);
    DungeonMap_Relocate((int)pvVar1);
    FileBuffer_Dtor(auStack_30, 2);
    return pvVar1;
}
