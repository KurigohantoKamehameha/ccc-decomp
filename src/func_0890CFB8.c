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
typedef struct List { int f0; Node *first; } List;
extern List D_08B6C3E0;
extern char D_089BE6B8[];
void *Heap_Get(int);
void *Heap_New(void *, unsigned int, int, int, char *, int);
void *Heap_NewTagged(void *, unsigned int, int, int, char *, int);
void func_0890D93C(Node *);
void func_0890E618(List *, Node *);
int func_088F00D8(Pack *);
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
Node *func_0890CFB8(const char *name, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *))
{
    Node *r = 0;
    Node *n;
    int bytes;
    if (flags & 4) n = Heap_NewTagged(Heap_Get(3), sizeof(Node), 2, 16, D_089BE6B8, 0x25D);
    else n = Heap_New(Heap_Get(3), sizeof(Node), 2, 16, D_089BE6B8, 0x25D);
    {
        Node *t = n;
        if (t) {
            func_0890D93C(t);
            r = t;
        }
    }
    n = r;
    if (!n) return 0;
    n->data = data;
    n->flags = flags | 1;
    n->refs = 1;
    n->size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.f0 = n->data;
    n->pack.count = func_088F00D8(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & 0x20000) && create && release) n->packRefs = create(bytes, 16);
    else if (flags & 4) n->packRefs = Heap_NewTagged(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x27C);
    else n->packRefs = Heap_New(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x284);
    memset(n->packRefs, 0, bytes);
    strcpy(n->name, name);
    func_0890E618(&D_08B6C3E0, n);
    return r;
}
