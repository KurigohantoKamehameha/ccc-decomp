extern "C" void *Heap_Get(int);
extern "C" void *Heap_New(void *, int, int, int, const char *, int);
extern "C" void func_088FB184(void *);
extern "C" void func_088FD4DC(void *, void *, int, int);
extern "C" void func_088FD518(void *, void *);
extern "C" void func_088FB654(void *, int, int, int, int, float);
extern "C" char D_089BDAE0[1];
inline void *operator new(unsigned, void *p) { return p; }
struct T {
    char pad[0x88];
    int f88;
    T() { func_088FB184(this); }
};
extern "C" T *func_088DE69C(int **arg0) {
    T *p = new (Heap_New(Heap_Get(3), 0x230, 0x23, 0x10, D_089BDAE0, 0x9D)) T;
    func_088FD4DC(p, *arg0, **arg0, 0);
    func_088FD518(p, *arg0);
    if (p->f88) func_088FB654(p, 0, 0, 1, 0, 0.0f);
    return p;
}
