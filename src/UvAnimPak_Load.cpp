extern "C" {
extern int g_ArrayHeaderSize;
extern const char D_089BE4A0[1];
void *Mem_New(unsigned);
void *Heap3_NewTagged(unsigned, int);
void *PackFile_Load(void *, int, void *, int, void *, int, unsigned char);
int PackFile_GetCount(void *);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void *UvAnimData_Ctor(void *);
void *CharaModelPak_ArrayNew(unsigned);
void *PackFile_GetData(void *, int);
void UvAnimData_Relocate(void *);
const char *PackFile_GetName(void *, int);
int atoi(const char *);
}

struct Elem {
    char p0[0x1C];
    void *data;
    int id;
};

struct Res {
    void *file;
    Elem *anims;
    int count;
    int refCount;

    static void *operator new(unsigned n) { return Mem_New(n); }

    static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
};

inline void *New(unsigned size)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(3), n, 0x25, 0x10, D_089BE4A0, 0x9D);
}

inline Elem *NewPool(int c)
{
    Elem *r = 0;
    int n;
    int p = (int)New((n = c) * sizeof(Elem) + g_ArrayHeaderSize);
    if (p) {
        int zd = g_ArrayHeaderSize;
        r = (Elem *)func_0898854C((char *)(p + zd), n, sizeof(Elem), UvAnimData_Ctor, 0);
    }
    return r;
}

extern "C" void *UvAnimPak_Load(const char *name, unsigned char pooled)
{
    Res *r;
    if (pooled) {
        r = new (1) Res;
        r->file = PackFile_Load((void *)name, 0, 0, -1, 0, 0, pooled);
        r->count = PackFile_GetCount(r->file);
        r->anims = NewPool(r->count);
    } else {
        r = new Res;
        r->file = PackFile_Load((void *)name, 0, 0, -1, 0, 0, 0);
        r->count = PackFile_GetCount(r->file);
        r->anims = (Elem *)func_089884F8(r->count, sizeof(Elem), UvAnimData_Ctor, 0, CharaModelPak_ArrayNew, 0, 0);
    }
    for (int i = 0; i < r->count; i++) {
        Elem *d = &r->anims[i];
        d->data = PackFile_GetData(r->file, i);
        UvAnimData_Relocate(&r->anims[i]);
        Elem *e = &r->anims[i];
        e->id = atoi(PackFile_GetName(r->file, i));
    }
    r->refCount = 1;
    return r;
}
