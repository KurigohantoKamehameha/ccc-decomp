extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);

void Model_FreeMemory(void *unused, void *p)
{
    if (p)
        Heap_FreeOrFail(Heap_Get(3), p);
}
}
