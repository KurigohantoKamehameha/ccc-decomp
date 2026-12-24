extern "C" int BlockHeap_Init(int, int, int, int);

extern "C" void Heap_InitBlock(int a, int b, int c, int d, int arg4)
{
    BlockHeap_Init(b, a, d, 1);
}
