#ifdef __cplusplus
extern "C" {
#endif
struct Block;
struct Heap {
    int size;
    int isExternal;
    int free_size;
    char header[0x10];
    int headSize;
    unsigned char headMagic;
    unsigned char headFlags;
    char pad[0x58 - 0x22];
    struct Block *headNext;
    struct Block *headPrev;
    void *current;
};
struct Block {
    unsigned int guard[4];
    int size;
    unsigned char magic;
    signed char flags;
    char pad[0x48 - 0x16];
    struct Heap *heap;
    void *next;
    void *prev;
};
void *memalign(int, int);
void *memset(void *, int, int);
int BlockHeap_Create(struct Heap *h, int size, int q) {
    struct Block *b = (struct Block *)memalign(0x40, size);
    memset(b, 0xCD, size);
    if (b) {
        h->size = size;
        h->free_size = size;
        h->headSize = 0x54;
        h->headMagic = 0xB3;
        h->headFlags = 1;
        h->headPrev = b;
        h->headNext = b;
        h->current = h->header;
        h->isExternal = q;
        b->size = size;
        b->magic = 0xB3;
        b->flags = 0;
        b->prev = h->header;
        b->next = h->header;
        b->heap = h;
        b->guard[0] = 0xCDCDCDCD;
        b->guard[1] = 0xCDCDCDCD;
        b->guard[2] = 0xCDCDCDCD;
        b->guard[3] = 0xCDCDCDCD;
        return 1;
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
