extern "C" {
extern char g_EdramHeap[];
extern char D_FFFFF[];
void *Heap_NewOrFail(void *, unsigned int, int, int, const char *, int);

void *Edram_New(unsigned int size, const char *file, int line)
{
    return Heap_NewOrFail(g_EdramHeap, size, (int)D_FFFFF, 0x10, file, line);
}
}
