struct F { int a; struct F *next; int flags; };
struct L { int a; struct F *head; };
#ifdef __cplusplus
extern "C" {
#endif
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
extern struct L D_08B6C3E0;
void ObjFile_FreeBuffers(struct F *);
void func_0890E5E8(struct F *);
void func_0890E5BC(struct F *, int);
int func_0890D438(int mask, int skip) {
    int n = 0;
    struct F *f, *next;
    for (f = D_08B6C3E0.head; f; f = next) {
        next = f->next;
        if ((f->flags & mask) && !(f->flags & skip)) {
            ObjFile_FreeBuffers(f);
            func_0890E5E8(f);
            func_0890E5BC(f, 0);
            Heap_FreeOrFail(Heap_Get(3), f);
            n++;
        }
    }
    return n;
}
#ifdef __cplusplus
}
#endif
