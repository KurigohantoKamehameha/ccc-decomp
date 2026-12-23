struct Obj { void *buf; };
extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void func_08915750(Obj *);
void Mem_Free(void *);
}
struct Holder {
    int flags;
    Obj *self;
    Holder(Obj *s, int f) { self = s; flags = f; }
};
extern "C" void func_08915154(Obj *self, int flags)
{
    int g = flags;
    Obj *q = self;
    if (q) {
        Holder h(q, g);
        void *heap = Heap_Get(3);
        q = h.self;
        Heap_FreeOrFail(heap, q->buf);
        func_08915750(h.self);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
