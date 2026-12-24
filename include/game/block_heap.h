#ifndef GAME_BLOCK_HEAP_H
#define GAME_BLOCK_HEAP_H

#include "game/vec.h"

typedef struct BlockHeapBlock {
    unsigned int guard[4];
    int size;
    unsigned char magic;
    unsigned char flags;
    char name[0x32];
    struct BlockHeap *owner;
    struct BlockHeapBlock *next;
    struct BlockHeapBlock *prev;
    char pad54[0x4];
} BlockHeapBlock;

typedef struct BlockHeap {
    int size;
    int isExternal;
    int freeSize;
    char head[0x54];
    struct BlockHeapBlock *current;
} BlockHeap;

#endif
