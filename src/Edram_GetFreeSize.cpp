extern "C" {
extern char g_EdramHeap[];
int Heap_GetFreeSize(void *);

int Edram_GetFreeSize(void)
{
    return Heap_GetFreeSize(g_EdramHeap);
}
}
