extern "C" void *BlockHeap_NewBack(void *, unsigned int, int, const char *, int);

extern "C" void *Heap_NewTaggedOrFail(void *h, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewBack(h, size, align, file, line);
}
