extern "C" void *Heap_Get(int);
extern "C" void *Heap_NewOrFail(void *, unsigned int, int, int, const char *, int);
extern "C" const char D_089BE034[];

extern "C" void *Mem_NewFromHeap(int heap, unsigned int size, int align)
{
    return Heap_NewOrFail(Heap_Get(heap), size, 1, align, D_089BE034, 0x123);
}
