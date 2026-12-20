typedef struct Pack { void *f0; int count; } Pack;
typedef struct Node {
    int f0;
    struct Node *next;
    unsigned int flags;
    int refs;
    void *data;
    int size;
    char name[0x40];
    int *packRefs;
    Pack pack;
    int heap;
    void *(*newFn)(int, int);
    void (*freeFn)(void *);
} Node;
extern char D_089BE6B8[];
void *Heap_Get(int);
void *Heap_New(void *, unsigned int, int, int, char *, int);
void Heap_Free(void *, void *);
void *Heap_NewTagged(void *, unsigned int, int, int, char *, int);
int func_088F00D8(Pack *);
void *memset(void *, int, unsigned int);
Node *func_0890D204(Node *n, int u, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int bytes;
    if (!n) return 0;
    if (n->packRefs) {
        if (n->freeFn) n->freeFn(n->packRefs);
        else Heap_Free(Heap_Get(n->heap), n->packRefs);
    }
    n->data = data;
    n->flags = flags | 1;
    n->refs = 1;
    n->size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.f0 = data;
    n->pack.count = func_088F00D8(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & 0x20000) && create && release) n->packRefs = create(bytes, 16);
    else if (flags & 4) n->packRefs = Heap_NewTagged(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2B6);
    else n->packRefs = Heap_New(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2BE);
    memset(n->packRefs, 0, bytes);
    return n;
}
