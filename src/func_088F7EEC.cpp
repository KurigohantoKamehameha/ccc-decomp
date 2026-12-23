extern "C" {
extern int D_08A2B958;
extern const char D_089BE4A0[1];
void *Mem_New(unsigned);
void *func_088E1A24(unsigned, int);
void *func_088EFFC0(void *, int, void *, int, void *, int, unsigned char);
int func_088F00D8(void *);
void *Heap_Get(int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void *func_0890776C(void *);
void *MotionPak_ArrayNew(unsigned);
void *func_088F0138(void *, int);
int func_08907910(void *);
const char *func_088F0230(void *, int);
int atoi(const char *);
}
struct Elem { void *data; int id; };
struct Res { void *file; Elem *e; int n; int f0C; static void *operator new(unsigned n) { return Mem_New(n); } static void *operator new(unsigned n, int k) { return func_088E1A24(n, k); } };
inline void *New(unsigned size) { unsigned n = size; return Heap_NewTaggedOrFail(Heap_Get(3), n, 0x24, 0x10, D_089BE4A0, 0x9E); }
inline Elem *NewPool(int c) { Elem *r = 0; int n; int p = (int)New((n = c) * sizeof(Elem) + D_08A2B958); if (p) { int zd = D_08A2B958; r = (Elem *)func_0898854C((char *)(p + zd), n, sizeof(Elem), func_0890776C, 0); } return r; }
extern "C" Res *func_088F7EEC(void *name, unsigned char pooled) {
    Res *r;
    if (pooled) {
        r = new (1) Res;
        r->file = func_088EFFC0(name, 0, 0, -1, 0, 0, pooled);
    } else {
        r = new Res;
        r->file = func_088EFFC0(name, 0, 0, -1, 0, 0, 0);
    }
    r->n = func_088F00D8(r->file);
    if (pooled) r->e = NewPool(r->n);
    else r->e = (Elem *)func_089884F8(r->n, sizeof(Elem), func_0890776C, 0, MotionPak_ArrayNew, 0, 0);
    for (int i = 0; i < r->n; i++) {
        void *p = func_088F0138(r->file, i);
        if (p) {
            r->e[i].data = p;
            func_08907910(&r->e[i]);
            Elem *e = &r->e[i];
            e->id = atoi(func_088F0230(r->file, i));
        }
    }
    r->f0C = 1;
    return r;
}
