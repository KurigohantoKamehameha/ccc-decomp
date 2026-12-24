#include "game/block_heap_funcs.h"

char *BlockHeap_GetBlockSize(char *a, int al)
{
    return (char *)((int)(a + al + 0x58 + al - 1) & -al);
}
