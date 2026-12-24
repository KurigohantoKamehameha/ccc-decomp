#ifndef GAME_BLOCK_HEAP_FUNCS_H
#define GAME_BLOCK_HEAP_FUNCS_H

struct BlockHeap;
struct BlockHeapBlock;

extern "C" {
int BlockHeap_Create(BlockHeap *blockHeap, int size, int q);
void BlockHeap_Free(void *arg0, void *arg1);
char *BlockHeap_GetBlockSize(char *a, int al);
int BlockHeap_GetFreeSize(BlockHeap *blockHeap);
int BlockHeap_Init(BlockHeap *blockHeap, BlockHeapBlock *blockHeapBlock, int size, int p3);
void *BlockHeap_NewBack(BlockHeap *blockHeap, int size0, int unit, const char *file, int line);
void *BlockHeap_NewFront(BlockHeap *blockHeap, int size0, int unit, const char *file, int line);
}

#endif
