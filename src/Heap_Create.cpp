extern "C" int BlockHeap_Create(int, int, int);

extern "C" int Heap_Create(int a, int b, int c)
{
    return BlockHeap_Create(a, c, 0);
}
