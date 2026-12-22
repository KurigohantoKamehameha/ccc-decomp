struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
extern "C" { void *func_088FB184(void *); void func_088FB21C(void *); void func_088FB1C4(void *, int); }
struct E1 { int a, b, c; float d, e; int p14[3]; V pos; };
struct P2 { int x, y; };
struct E2 { P2 v[76]; };
struct TagA {}; struct TagB {}; struct TagC {};
template<class T> inline T *Cpy2(T *f, T *l, T *o, const TagA &, const TagB &) { for (int n = l - f; n > 0; --n) { *o = *f; ++f; ++o; } return o; }
template<class T> inline T *Cpy(T *f, T *l, T *o) { return Cpy2(f, l, o, TagA(), TagB()); }
inline void Des(E1 *) {}
inline void Des(E2 *p) { if (p) { func_088FB21C(&p->v[6]); func_088FB1C4(&p->v[6], 2); } }
template<class T> inline void Des2(T *f, T *l, const TagC &) { for (; f != l; ++f) Des(f); }
template<class T> struct Vec {
    T *s, *f, *e;
    unsigned int size() const { return f - s; }
    T *erase(T *a, T *b) { T *i = Cpy2(b, f, a, TagA(), TagB()); Des2(i, f, TagC()); f = i; return a; }
    void clear() { T *l = f; T *i = Cpy2(l, l, s, TagA(), TagB()); T *z = f; Des2(i, z, TagC()); f = i; }
};
struct Fld { char p[0x150]; Vec<E1> v1; Vec<E2> v2; };
extern "C" E2 *func_08960D50(Fld *); extern "C" E2 *func_08960D80(Fld *);
extern "C" void func_08960DE8(Fld *o)
{
    if (o->v1.size()) o->v1.clear();
    if (o->v2.size()) {
        E2 *it = func_08960D50(o);
        E2 *end = func_08960D80(o);
        for (; it != end; ++it) func_088FB21C(&it->v[6]);
        o->v2.clear();
    }
}
