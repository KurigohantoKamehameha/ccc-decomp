extern "C" {
extern const char D_08A1F760[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
struct Anim;
void func_0890776C(Anim *);
void func_08907910(Anim *);
int EffectModel_AddMotion(struct Handle *, void *, int, int *);
}
inline void *operator new(unsigned int, void *p) { return p; }
struct Anim { void *f00; int f04; int f08, f0C; Anim() { func_0890776C(this); } };
struct Handle { int f00, f04; Anim *f08; };
template<class T> struct R { T *p; R() {} R(T *q) { p = q; } };
int EffectModel_AddMotion(Handle *h, void *data, int unused, int *out) {
    Anim *z = 0;
    R<Anim> r(z);
    Anim *a = (Anim *)Heap_NewOrFail(Heap_Get(3), 0x10, 0x24, 0x10, D_08A1F760, 0x9D);
    { Anim *c = r.p; if (a) { func_0890776C(a); c = a; } a = c; }
    if (a && data) {
        a->f00 = data;
        func_08907910(a);
        a->f04 = 0;
        if (out) *out = a->f04;
        h->f08 = a;
        return 1;
    }
    return 0;
}
