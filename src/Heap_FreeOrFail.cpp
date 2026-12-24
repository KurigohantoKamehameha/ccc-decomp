extern "C" void BlockHeap_Free(void *, void *);

extern "C" void Heap_FreeOrFail(void *h, void *p)
{
    BlockHeap_Free(h, p);
}
