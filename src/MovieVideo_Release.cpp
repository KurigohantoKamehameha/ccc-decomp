extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
int sceKernelDeleteSema(int);
int sceKernelDeleteEventFlag(int);
}
struct Stream {
    int sema;
    int event;
    void **bufs;
    int fC;
    void *work;
    int f14[3];
    int count;
};
struct Holder {
    int off;
    int i;
    Holder(int o, int k) { i = k; off = o; }
};
inline void *&At(void **t, int off) { return *(void **)((char *)t + off); }
extern "C" int MovieVideo_Release(Stream *s)
{
    int i, off;
    sceKernelDeleteSema(s->sema);
    sceKernelDeleteEventFlag(s->event);
    if (s->bufs) {
        i = 0;
        if (i < s->count) {
            off = 0;
            do {
                if (At(s->bufs, off)) {
                    Holder h(off, i);
                    Heap_FreeOrFail(Heap_Get(3), At(s->bufs, h.off));
                    void **t = s->bufs;
                    int o = h.off;
                    i = h.i;
                    At(t, o) = 0;
                    off = o;
                }
                i++;
                off += 4;
            } while (i < s->count);
        }
        Heap_FreeOrFail(Heap_Get(3), s->bufs);
        s->bufs = 0;
    }
    if (s->work) {
        Heap_FreeOrFail(Heap_Get(3), s->work);
        s->work = 0;
    }
    return 0;
}
