extern "C" {
extern char *g_EdramHeapBase;
extern char g_EdramHeap[];
extern const char D_089BE0B0[];
void Heap_InitBlock(char *, void *, const char *, int, int);

void Edram_InitHeap(void)
{
    Heap_InitBlock(g_EdramHeapBase, g_EdramHeap, D_089BE0B0, 0xE0000, 0);
}
}
