extern "C" int BlockHeap_GetFreeSize(void *);

extern "C" int Heap_GetFreeSize(void *h)
{
    return BlockHeap_GetFreeSize(h);
}
