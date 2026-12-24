extern "C" void *BlockHeap_NewFront(void *, unsigned int, int, const char *, int);

extern "C" void *Heap_NewOrFail(void *h, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewFront(h, size, align, file, line);
}
