#ifdef __cplusplus
extern "C" {
#endif
struct Block;
struct Heap {
    int size;
    int f4;
    int free_size;
    char header[0x10];
    int f1C;
    unsigned char f20;
    unsigned char f21;
    char pad[0x58 - 0x22];
    struct Block *f58;
    struct Block *f5C;
    void *f60;
};
struct Block {
    unsigned int guard[4];
    int size;
    unsigned char f14;
    signed char f15;
    char pad[0x48 - 0x16];
    struct Heap *heap;
    void *f4C;
    void *f50;
};
void *memalign(int, int);
void *memset(void *, int, int);
int BlockHeap_Create(struct Heap *h, int size, int q) {
    struct Block *b = (struct Block *)memalign(0x40, size);
    memset(b, 0xCD, size);
    if (b) {
        h->size = size;
        h->free_size = size;
        h->f1C = 0x54;
        h->f20 = 0xB3;
        h->f21 = 1;
        h->f5C = b;
        h->f58 = b;
        h->f60 = h->header;
        h->f4 = q;
        b->size = size;
        b->f14 = 0xB3;
        b->f15 = 0;
        b->f50 = h->header;
        b->f4C = h->header;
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
