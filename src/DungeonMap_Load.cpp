#include "game/dungeon_map_funcs.h"
#include "game/file_buffer_funcs.h"
#include "game/file_funcs.h"

extern "C" {
void *DungeonMap_Load(char *param_1)
{
    void *pvVar1;
    unsigned char auStack_30[28];

    FileBuffer_Ctor((FileBuffer *)auStack_30);
    pvVar1 = File_Load(param_1, 0, (int)((unsigned int *)0x0), -1, (int)((unsigned char *)0x0), 0);
    DungeonMap_Relocate(pvVar1);
    FileBuffer_Dtor((FileBuffer *)auStack_30, 2);
    return pvVar1;
}
}
