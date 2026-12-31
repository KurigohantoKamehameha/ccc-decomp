#ifndef GAME_BLOCK_HEAP_H
#define GAME_BLOCK_HEAP_H

#include "game/ref.h"
#include "game/vec.h"

enum BlockFlag {
    BLOCK_USED = 0x1,
    BLOCK_FROM_END = 0x2
};

typedef struct BlockHeapBlock {
    unsigned int guard[4];
    int size;
    unsigned char magic;
    unsigned char flags;
    char name[0x32];
    REF(struct BlockHeap) owner;
    REF(struct BlockHeapBlock) next;
    REF(struct BlockHeapBlock) prev;
} BlockHeapBlock;

typedef struct BlockHeap {
    int size;
    int isExternal;
    int freeSize;
    BlockHeapBlock head;
    REF(struct BlockHeapBlock) current;
} BlockHeap;

#endif
