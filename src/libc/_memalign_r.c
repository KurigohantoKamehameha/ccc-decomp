struct Chunk { unsigned previousSize; unsigned size; struct Chunk *next; struct Chunk *previous; };
struct Reent;
extern struct Chunk *D_08A2C040[];
extern unsigned D_08A2C448;
extern unsigned D_08A2C44C;
extern void __malloc_lock(struct Reent *);
extern void __malloc_unlock(struct Reent *);
extern void *_malloc_r(struct Reent *, unsigned);
extern void _free_r(struct Reent *, void *);

void *_memalign_r(struct Reent *reent, unsigned alignment, unsigned bytes)
{
    unsigned size, lead, total;
    struct Chunk *chunk, *rest;
    char *memory, *aligned;
    if (alignment <= 0x10)
        return _malloc_r(reent, bytes);
    if (alignment < 0x10)
        alignment = 0x10;
    size = (int)(bytes + 0x13) < 0x1F ? 0x10 : (bytes + 0x13) & ~0xF;
    memory = (char *)_malloc_r(reent, alignment + size + 0x10);
    if (memory == 0)
        return 0;
    __malloc_lock(reent);
    chunk = (struct Chunk *)(memory - 8);
    if ((unsigned)memory % alignment == 0) {
    } else {
        aligned = (char *)(((unsigned)(memory + alignment - 1) & -alignment) - 8);
        if (aligned - (char *)chunk < 0x10)
            aligned += alignment;
        lead = aligned - (char *)chunk;
        total = (chunk->size & ~3) - lead;
        rest = (struct Chunk *)aligned;
        rest->size = total | 1;
        ((struct Chunk *)((char *)rest + total))->size |= 1;
        chunk->size = (chunk->size & 1) | lead;
        _free_r(reent, (char *)chunk + 8);
        chunk = rest;
    }
    total = (chunk->size & ~3) - size;
    if ((int)total >= 0x10) {
        rest = (struct Chunk *)((char *)chunk + size);
        rest->size = total | 1;
        chunk->size = (chunk->size & 1) | size;
        _free_r(reent, (char *)rest + 8);
    }
    __malloc_unlock(reent);
    return (char *)chunk + 8;
}
