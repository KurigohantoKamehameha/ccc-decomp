#include "game/stl.h"
struct E { unsigned char f0, f1; int v; };
struct B2 { unsigned char a, b; };
template<class T, int N> struct Arr { T v[N]; T &operator[](int i) { return v[i]; } };
inline unsigned char Ga(B2 *p, int i) { return p[i].a; }
inline unsigned char Gb(E *p, int i) { return p[i].f1; }
template<class T> inline B2 &Gc(T &p, int i) { return p[i]; }
template<class T> inline E &Gd(T &p, int i) { return p[i]; }
struct S { int a; List<S *> l; List<S *>::iterator i1, i2; int f10; Arr<B2, 8> f14; Arr<E, 2> e; unsigned char f34, f35; char p36[0xE]; virtual ~S(); virtual void v1(); virtual void v2(); inline bool On(int k, int id) { B2 *p = &f14[0]; E *q = &e[0]; return p[id].a && q[k].f1; } static inline void operator delete(void *p) { Mem_Free(p); } };
extern "C" void Task_RunPriority(S *s, int k, int id)
{
    if (s->f14[id].a && s->e[k].f1) {
        if (s->e[k].f0 && s->e[k].v == id) {
            switch (k) {
                case 0:
                if (!s->f34) s->v1();
                s->f35 = 1;
                break;
                case 1:
                if (s->f35 && !s->f34) s->v2();
                break;
            }
        }
        if (s->l.size()) {
            List<S *>::iterator &cur = s->i1;
            cur = s->l.begin();
            while (cur != s->l.end()) {
                List<S *>::iterator it = cur;
                S *t = *cur;
                if (t->On(k, id)) Task_RunPriority(t, k, id);
                if (!s->l.size()) break;
                if (cur == s->l.end()) break;
                if (cur == it) ++cur;
                if (t->f34) delete t;
            }
            cur = s->l.end();
        }
    }
}
