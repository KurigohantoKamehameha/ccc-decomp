extern "C" void *Heap_Get(int);
extern "C" void Heap_FreeOrFail(void *, void *);

extern "C" void Mem_Free(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
