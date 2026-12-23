typedef struct Entry {
    int f0;
    struct Entry *next;
    unsigned int flags;
    int refs;
    void *data;
    int size;
    char name[0x40];
    int *packRefs;
    void *pack;
    int count;
    int heap;
    void *(*newFn)(int, int);
    void (*freeFn)(void *);
} Entry;
typedef struct EntryList { int f0; Entry *first; } EntryList;
extern EntryList D_08B6C3E0;
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void func_0890E5E8(Entry *);
void func_0890E5BC(Entry *, int);
static inline void FreeBuffers(Entry *e) {
    if (e->data) {
        if (e->freeFn) e->freeFn(e->data);
        else Heap_FreeOrFail(Heap_Get(e->heap), e->data);
    }
    if (e->packRefs) {
        if (e->freeFn) e->freeFn(e->packRefs);
        else Heap_FreeOrFail(Heap_Get(e->heap), e->packRefs);
    }
}
int func_0890D56C(void) {
    int n = 0;
    Entry *next = 0;
    Entry *e = D_08B6C3E0.first;
    while (e) {
        next = e->next;
        if (e->flags & 0x10) {
            FreeBuffers(e);
            func_0890E5E8(e);
            func_0890E5BC(e, 0);
            Heap_FreeOrFail(Heap_Get(3), e);
            n++;
        }
        e = next;
    }
    return n;
}
