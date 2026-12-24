extern "C" {
extern const char D_089BE000[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);

void *Heap3_NewTagged(int size, int tagged)
{
    if (tagged)
        return Heap_NewTaggedOrFail(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9E);
    return Heap_NewOrFail(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9D);
}
}
