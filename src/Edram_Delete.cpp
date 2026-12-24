extern "C" {
extern char g_EdramHeap[];
void Heap_FreeOrFail(void *, void *);

void Edram_Delete(void *p)
{
    Heap_FreeOrFail(g_EdramHeap, p);
}
}
