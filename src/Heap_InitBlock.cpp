extern "C" int BlockHeap_Init(int, int, int, int);

extern "C" int Heap_InitBlock(int a, int b, int c, int d)
{
    return BlockHeap_Init(b, a, d, 1);
}
