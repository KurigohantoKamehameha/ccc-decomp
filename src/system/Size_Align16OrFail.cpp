#include "game/block_heap_funcs.h"
#include "game/size_funcs.h"

extern "C" {
int Size_Align16OrFail(int size)
{
    return (int)BlockHeap_GetBlockSize((char *)size, 0x10);
}
}
