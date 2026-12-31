#ifndef GAME_BLOCK_HEAP_FUNCS_H
#define GAME_BLOCK_HEAP_FUNCS_H

#include "game/addr.h"

typedef struct BlockHeap BlockHeap;
typedef struct BlockHeapBlock BlockHeapBlock;

#ifdef __cplusplus
extern "C" {
#endif
int BlockHeap_Create(BlockHeap *blockHeap, int size, int isExternal);
void BlockHeap_Free(void *heap, void *ptr);
char *BlockHeap_GetBlockSize(char *a, int align);
int BlockHeap_GetFreeSize(BlockHeap *blockHeap);
int BlockHeap_Init(BlockHeap *blockHeap, BlockHeapBlock *blockHeapBlock, int size, int isExternal);
void *BlockHeap_NewBack(BlockHeap *blockHeap, Addr size0, int unit, const char *file, int line);
void *BlockHeap_NewFront(BlockHeap *blockHeap, Addr size0, int unit, const char *file, int line);
#ifdef __cplusplus
}
#endif

#endif
