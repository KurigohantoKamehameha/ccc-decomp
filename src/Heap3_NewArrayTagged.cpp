extern "C" {
extern const char D_089BE000[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);

static inline void *New(int size, const char *file, int tagged)
{
    if (tagged)
        return Heap_NewTaggedOrFail(Heap_Get(3), size, 2, 0x10, file, 0x9E);
    return Heap_NewOrFail(Heap_Get(3), size, 2, 0x10, file, 0x9D);
}

void *Heap3_NewArrayTagged(int size, int tagged)
{
    return New(size, D_089BE000, tagged);
}
}
