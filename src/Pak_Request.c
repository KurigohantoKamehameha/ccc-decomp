typedef struct Link { void *owner; void *next; void *prev; } Link;
typedef struct Req {
    char name[0x40];
    unsigned int flags;
    int state;
    long long fileSize;
    int buffer;
    int heap;
    void *(*create)(int, int);
    void (*release)(void *);
    Link link;
} Req;
typedef struct Node { char p[0x10]; void *data; int size; } Node;
extern char D_089BE710[];
extern char D_089BE718[];
extern long long D_089BE708;
extern void *g_FileTaskPool;
extern Link g_FileTaskList;
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
int FileTask_FindByBaseName(const char *);
Node *ObjFile_FindEntry(const char *);
void *Lz_Decode(void *, int, int *, void *(*)(int, int), void (*)(void *));
int File_PickHeap(int, const char *);
void *ObjFile_CreatePackEntry(const char *, void *, unsigned int, int, int, void *(*)(int, int), void (*)(void *));
Req *FixedPool_Take(void *);
void DList_Init(Link *);
void DList_InsertBefore(Link *, Link *);
int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *))
{
    char path[256];
    int size;
    Node *n;
    Req *r;
    if (FileTask_FindByBaseName(name)) return 1;
    sprintf(path, D_089BE710, name);
    if (ObjFile_FindEntry(path)) return 2;
    sprintf(path, D_089BE718, name);
    n = ObjFile_FindEntry(path);
    if (n) {
        void *buf;
        int h;
        size = 0;
        buf = Lz_Decode(n->data, n->size, &size, create, release);
        sprintf(path, D_089BE710, name);
        if (create && release) flags |= 0x20000;
        h = File_PickHeap(heap, path);
        ObjFile_CreatePackEntry(path, buf, flags, size, h, create, release);
        return 1;
    }
    r = FixedPool_Take(g_FileTaskPool);
    if (r) {
        DList_Init(&r->link);
        r->flags = 0;
        r->state = 0;
        r->fileSize = D_089BE708;
        r->buffer = 0;
        r->heap = -1;
        r->create = 0;
        r->release = 0;
        r->link.owner = r;
        r->flags = flags;
        r->state = 0;
        r->buffer = 0;
        if (create && release) {
            r->create = create;
            r->release = release;
            r->flags |= 0x20000;
        }
        if (flags & 0x40) strcpy(r->name, name);
        else if (flags & 0x10) {
            r->flags |= 4;
            sprintf(r->name, D_089BE718, name);
        } else {
            sprintf(r->name, D_089BE710, name);
            r->flags |= 0x80;
        }
        r->heap = File_PickHeap(heap, r->name);
        DList_InsertBefore(&g_FileTaskList, &r->link);
        return 1;
    }
    return 0;
}
