#include "game/addr.h"
#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/block_heap_globals.h"
#include "game/libc_funcs.h"
#include "game/size_funcs.h"

int Size_Align16OrFail(int size)
{
    return (Addr)BlockHeap_GetBlockSize((char *)size, 0x10);
}

int BlockHeap_Create(BlockHeap *blockHeap, int size, int isExternal)
{
    BlockHeapBlock *block = (BlockHeapBlock *)memalign(0x40, size);
    // Fills the block before testing whether it exists.
    memset(block, 0xCD, size);
    if (block) {
        blockHeap->size = size;
        blockHeap->freeSize = size;
        blockHeap->head.size = 0x54;
        blockHeap->head.magic = 0xB3;
        blockHeap->head.flags = BLOCK_USED;
        blockHeap->head.prev = block;
        blockHeap->head.next = block;
        blockHeap->current = &blockHeap->head;
        blockHeap->isExternal = isExternal;
        block->size = size;
        block->magic = 0xB3;
        block->flags = 0;
        block->prev = &blockHeap->head;
        block->next = &blockHeap->head;
        block->owner = blockHeap;
        block->guard[0] = 0xCDCDCDCD;
        block->guard[1] = 0xCDCDCDCD;
        block->guard[2] = 0xCDCDCDCD;
        block->guard[3] = 0xCDCDCDCD;
        return 1;
    }
    return 0;
}

static inline char *Al(char *a, int align)
{
    return (char *)((Addr)(a + align + 0x58 + align - 1) & -align);
}

void *BlockHeap_NewFront(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int alignedSize = (Addr)Al((char *)size0, unit);
    BlockHeapBlock *block = blockHeap->current;
    do {
        if (!(block->flags & BLOCK_USED) && block->size >= alignedSize) {
            unsigned int remaining = block->size - alignedSize;
            if (remaining >= 0x69) {
                BlockHeapBlock *nextBlock = (BlockHeapBlock *)((char *)block + alignedSize);
                nextBlock->size = remaining;
                nextBlock->magic = 0xB3;
                nextBlock->flags = 0;
                nextBlock->guard[0] = 0xCDCDCDCD;
                nextBlock->guard[1] = 0xCDCDCDCD;
                nextBlock->guard[2] = 0xCDCDCDCD;
                nextBlock->guard[3] = 0xCDCDCDCD;
                block->next->prev = nextBlock;
                nextBlock->next = block->next;
                block->next = nextBlock;
                nextBlock->prev = block;
                block->size = alignedSize;
                block->flags = BLOCK_USED;
            } else {
                block->flags = BLOCK_USED;
            }
            block->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(block->name, "%s(%d): %dbyte\n", &file[strlen(file) - len], line, size0);
            blockHeap->current = block;
            int offset = (((Addr)block + unit + 87) & -unit) - (Addr)block - 88;
            char *ptr = (char *)block + offset + 88;
            ptr[-4] = offset;
            memset(ptr, 0xCD, size0);
            blockHeap->freeSize -= block->size;
            return ptr;
        }
        block = block->next;
    } while (block != blockHeap->current);
    return 0;
}

static inline void Init(BlockHeapBlock *block, int size, int flags)
{
    block->size = size;
    block->magic = 0xB3;
    block->flags = flags;
    block->guard[0] = 0xCDCDCDCD;
    block->guard[1] = 0xCDCDCDCD;
    block->guard[2] = 0xCDCDCDCD;
    block->guard[3] = 0xCDCDCDCD;
}

void *BlockHeap_NewBack(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int alignedSize = (Addr)Al((char *)size0, unit);
    BlockHeapBlock *end = ((BlockHeapBlock *)&blockHeap->head);
    BlockHeapBlock *block = end->prev;
    while (block != end) {
        if (!(block->flags & BLOCK_USED) && block->size >= alignedSize) {
            unsigned int remaining = block->size - alignedSize;
            if (remaining >= 0x69) {
                BlockHeapBlock *newBlock = (BlockHeapBlock *)((char *)block + block->size - alignedSize);
                Init(newBlock, alignedSize, BLOCK_USED | BLOCK_FROM_END);
                block->next->prev = newBlock;
                newBlock->next = block->next;
                block->next = newBlock;
                newBlock->prev = block;
                block->size -= alignedSize;
                block = newBlock;
            } else {
                block->flags = BLOCK_USED | BLOCK_FROM_END;
            }
            block->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(block->name, "%s(%d): %dbyte\n", &file[strlen(file) - len], line, size0);
            int offset = (((Addr)block + unit + 87) & -unit) - (Addr)block - 88;
            char *ptr = (char *)block + offset + 88;
            ptr[-4] = offset;
            blockHeap->freeSize -= block->size;
            return ptr;
        }
        block = block->prev;
    }
    return 0;
}

char *BlockHeap_GetBlockSize(char *a, int align)
{
    return (char *)((Addr)(a + align + 0x58 + align - 1) & -align);
}

int BlockHeap_GetFreeSize(BlockHeap *blockHeap)
{
    return blockHeap->freeSize;
}

int BlockHeap_Init(BlockHeap *blockHeap, BlockHeapBlock *blockHeapBlock, int size, int isExternal)
{
    struct BlockHeap *heap = blockHeap;
    struct BlockHeapBlock *block = blockHeapBlock;
    // Same mistake as in BlockHeap_Create.
    memset(block, 0xCD, size);
    if (!block)
        return 0;
    blockHeap->size = size;
    blockHeap->freeSize = size;
    blockHeap->isExternal = isExternal;
    blockHeap->head.size = 0x54;
    blockHeap->head.magic = 0xB3;
    blockHeap->head.flags = BLOCK_USED;
    blockHeap->head.prev = block;
    blockHeap->head.next = block;
    blockHeap->current = (BlockHeapBlock *)&blockHeap->head.guard[0];
    block->size = size;
    block->magic = 0xB3;
    block->flags = 0;
    block->prev = (BlockHeapBlock *)&blockHeap->head.guard[0];
    block->next = (BlockHeapBlock *)&blockHeap->head.guard[0];
    block->owner = blockHeap;
    block->guard[0] = 0xCDCDCDCD;
    block->guard[1] = 0xCDCDCDCD;
    block->guard[2] = 0xCDCDCDCD;
    block->guard[3] = 0xCDCDCDCD;
    return 1;
}

extern unsigned char g_BlockHeapFillFreed;

void BlockHeap_Free(void *heap, void *ptr)
{
    BlockHeapBlock *temp;
    BlockHeapBlock *next;
    BlockHeapBlock *prev;
    BlockHeapBlock *block;

    block = (BlockHeapBlock *)((char *)ptr - ((signed char *)ptr)[-4] - 0x58);
    block->owner = 0;
    ((BlockHeap *)heap)->freeSize += block->size;
    if (g_BlockHeapFillFreed == 1) {
        memset(ptr, 0xCD, block->size - ((char *)ptr - (char *)block));
    }
    next = block->prev;
    prev = block->next;
    if (!(next->flags & BLOCK_USED)) {
        prev->prev = next;
        next->next = block->next;
        temp = block->prev;
        temp->size += block->size;
        block = block->prev;
        prev = block->next;
    }
    if (!(prev->flags & BLOCK_USED)) {
        prev->next->prev = block;
        block->size += block->next->size;
        block->next = block->next->next;
    }
    if (!(block->flags & BLOCK_FROM_END)) {
        ((BlockHeap *)heap)->current = block->prev;
    }
    block->flags = 0;
}
