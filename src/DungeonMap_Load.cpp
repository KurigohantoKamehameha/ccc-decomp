#include "game/funcs.h"

extern "C" {
int FileBuffer_Ctor(...);
int FileBuffer_Dtor(...);
int DungeonMap_Relocate(...);

void *DungeonMap_Load(void *param_1)

{
    void *pvVar1;
    unsigned char auStack_30[28];

    FileBuffer_Ctor(auStack_30);
    pvVar1 = File_Load(param_1, 0, (int)((unsigned int *)0x0), -1, (int)((unsigned char *)0x0), 0);
    DungeonMap_Relocate((int)pvVar1);
    FileBuffer_Dtor(auStack_30, 2);
    return pvVar1;
}
}
