#ifndef GAME_BLOCK_HEAP_H
#define GAME_BLOCK_HEAP_H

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
    struct BlockHeap *owner;
    struct BlockHeapBlock *next;
    struct BlockHeapBlock *prev;
} BlockHeapBlock;

typedef struct BlockHeap {
    int size;
    int isExternal;
    int freeSize;
    BlockHeapBlock head;
    struct BlockHeapBlock *current;
} BlockHeap;

#endif
