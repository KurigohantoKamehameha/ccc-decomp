struct Mutex { int a, b; };
struct Obj { int ev; Mutex *buf; int Init(); void Term(); };
extern "C" {
extern char D_08A1D300[1];
extern char D_08A1D334[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void Heap_FreeOrFail(void *, void *);
int Mutex_Init(Mutex *);
void func_08918B5C(Mutex *);
int sceKernelCreateEventFlag(const char *, int, int, int);
int sceKernelDeleteEventFlag(int);
int func_08916CBC(Obj *o);
}
inline void *operator new(unsigned int n, int h) { return Heap_NewOrFail(Heap_Get(h), n, 2, 0x10, D_08A1D300, 0x9D); }
inline void *operator new(unsigned int n, void *h, int l) { return Heap_NewOrFail(h, n, 2, 0x10, D_08A1D300, l); }
int func_08916CBC(Obj *o) {
    int r;
    o->buf = 0;
    o->buf = new (3) Mutex; if (!o->buf) r = -1;
    else {
        r = Mutex_Init(o->buf);
        if (r >= 0) {
            o->ev = sceKernelCreateEventFlag(D_08A1D334, 0x200, 0, 0);
            goto done;
        }
    }
    sceKernelDeleteEventFlag(o->ev);
    if (o->buf) {
        func_08918B5C(o->buf);
        Heap_FreeOrFail(Heap_Get(3), o->buf);
        o->buf = 0;
    }
done:
    return r;
}
