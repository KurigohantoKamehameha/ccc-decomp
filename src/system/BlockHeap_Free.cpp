#ifdef __cplusplus
extern "C" {
#endif
int memset(int, int, int);
extern unsigned char D_08A29A00;

void BlockHeap_Free(void *heap, void *ptr)
{
    void *temp_a0;
    void *next;
    void *prev;
    void *block;

    block = (ptr - (*(signed char *)((char *)ptr + -4))) - 0x58;
    (*(int *)((char *)block + 0x48)) = 0;
    (*(int *)((char *)heap + 8)) = (int)((*(int *)((char *)heap + 8)) + (*(int *)((char *)block + 0x10)));
    if (D_08A29A00 == 1) {
        memset(ptr, 0xCD, (*(int *)((char *)block + 0x10)) - (ptr - block));
    }
    next = (*(void **)((char *)block + 0x50));
    prev = (*(void **)((char *)block + 0x4C));
    if (!((*(unsigned char *)((char *)next + 0x15)) & 1)) {
        (*(void **)((char *)prev + 0x50)) = next;
        (*(void **)((char *)next + 0x4C)) = (void *)(*(void **)((char *)block + 0x4C));
        temp_a0 = (*(void **)((char *)block + 0x50));
        (*(int *)((char *)temp_a0 + 0x10)) =
            (int)((*(int *)((char *)temp_a0 + 0x10)) + (*(int *)((char *)block + 0x10)));
        block = (*(void **)((char *)block + 0x50));
        prev = (*(void **)((char *)block + 0x4C));
    }
    if (!((*(unsigned char *)((char *)prev + 0x15)) & 1)) {
        (*(void **)((char *)((*(void **)((char *)prev + 0x4C))) + 0x50)) = block;
        (*(int *)((char *)block + 0x10)) =
            (int)((*(int *)((char *)block + 0x10)) + (*(int *)((char *)((*(void **)((char *)block + 0x4C))) + 0x10)));
        (*(void **)((char *)block + 0x4C)) = (void *)(*(void **)((char *)((*(void **)((char *)block + 0x4C))) + 0x4C));
    }
    if (!((*(unsigned char *)((char *)block + 0x15)) & 2)) {
        (*(int *)((char *)heap + 0x60)) = (int)(*(int *)((char *)block + 0x50));
    }
    (*(unsigned char *)((char *)block + 0x15)) = 0U;
}

#ifdef __cplusplus
}
#endif
