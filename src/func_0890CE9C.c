typedef struct FileEnt { char p0[8]; unsigned int flags; int refs; int mode; int heap; char name[0x64 - 0x18]; int owner; char p68[0x70 - 0x68]; } FileEnt;
extern char D_089BE6B8[1];
extern char D_08B6C3E0[1];
extern void *Heap_Get(int);
extern void *Heap_New(void *, int, int, int, const char *, int);
extern void *Heap_NewTagged(void *, int, int, int, const char *, int);
extern void func_0890D93C(void *);
extern char *strcpy(char *, const char *);
extern void func_0890E618(void *, FileEnt *);
FileEnt *func_0890CE9C(const char *name, int mode, unsigned int flags, int heap, int owner)
{
    FileEnt *e = 0;
    void *m;
    if (flags & 4) m = Heap_NewTagged(Heap_Get(3), sizeof(FileEnt), 2, 0x10, D_089BE6B8, 0x23C);
    else m = Heap_New(Heap_Get(3), sizeof(FileEnt), 2, 0x10, D_089BE6B8, 0x23C);
    {
        void *n = m;
        if (n) {
            func_0890D93C(n);
            e = n;
        }
    }
    e->mode = mode;
    e->flags = flags | 0x10;
    e->refs = 1;
    e->heap = heap;
    e->owner = owner;
    strcpy(e->name, name);
    func_0890E618(D_08B6C3E0, e);
    return e;
}
