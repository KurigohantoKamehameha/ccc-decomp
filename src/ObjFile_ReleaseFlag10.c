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
extern EntryList g_ObjFileList;
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void ListLink_Remove(Entry *);
void ListLink_Dtor(Entry *, int);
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
int ObjFile_ReleaseFlag10(void) {
    int n = 0;
    Entry *next = 0;
    Entry *e = g_ObjFileList.first;
    while (e) {
        next = e->next;
        if (e->flags & 0x10) {
            FreeBuffers(e);
            ListLink_Remove(e);
            ListLink_Dtor(e, 0);
            Heap_FreeOrFail(Heap_Get(3), e);
            n++;
        }
        e = next;
    }
    return n;
}
