void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void func_088FB4B8(void *unused, void *p)
{
    if (p) Heap_FreeOrFail(Heap_Get(3), p);
}
