#include "game/block_heap_funcs.h"
#include "game/size_funcs.h"

extern "C" {
int Size_Align16OrFail(int a)
{
    return (int)BlockHeap_GetBlockSize((char *)a, 0x10);
}
}
