#include "game/block_heap.h"
extern "C" {
int strlen(const char *);
int sprintf(char *, const char *, ...);
void *memset(void *, int, unsigned int);
extern char D_089BE6A0[1];

static inline char *Al(char *a, int al)
{
    return (char *)((int)(a + al + 0x58 + al - 1) & -al);
}

void *BlockHeap_NewFront(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int sz = (int)Al((char *)size0, unit);
    BlockHeapBlock *b = blockHeap->current;
    do {
        if (!(b->flags & 1) && b->size >= sz) {
            unsigned int rem = b->size - sz;
            if (rem >= 0x69) {
                BlockHeapBlock *q = (BlockHeapBlock *)((char *)b + sz);
                q->size = rem;
                q->magic = 0xB3;
                q->flags = 0;
                q->guard[0] = 0xCDCDCDCD;
                q->guard[1] = 0xCDCDCDCD;
                q->guard[2] = 0xCDCDCDCD;
                q->guard[3] = 0xCDCDCDCD;
                b->next->prev = q;
                q->next = b->next;
                b->next = q;
                q->prev = b;
                b->size = sz;
                b->flags = 1;
            } else {
                b->flags = 1;
            }
            b->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(b->name, D_089BE6A0, &file[strlen(file) - len], line, size0);
            blockHeap->current = b;
            int off = (((int)b + unit + 87) & -unit) - (int)b - 88;
            char *p = (char *)b + off + 88;
            p[-4] = off;
            memset(p, 0xCD, size0);
            blockHeap->freeSize -= b->size;
            return p;
        }
        b = b->next;
    } while (b != blockHeap->current);
    return 0;
}
}
