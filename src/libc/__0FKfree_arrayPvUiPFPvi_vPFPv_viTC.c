extern void Mem_FreeHeap3(void *);
typedef void (*Free)(void *);
typedef void (*FreeSized)(void *, unsigned);

void __0FKfree_arrayPvUiPFPvi_vPFPv_viTC(char *array, unsigned size, unsigned width, Free release, int sized, int prefix)
{
    char *base = array - prefix;
    size = prefix + size;
    if (release == 0)
        Mem_FreeHeap3(base);
    else if (sized != 0)
        ((FreeSized)release)(base, size);
    else
        release(base);
}
