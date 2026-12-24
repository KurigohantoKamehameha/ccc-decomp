#include "game/stl.h"
#include "game/mem_funcs.h"

struct E {
    unsigned char active, enabled;
    int priority;
};

struct B2 {
    unsigned char enabled, used;
};

template <class T, int N> struct Arr {
    T v[N];

    T &operator[](int i) { return v[i]; }
};

inline unsigned char Ga(B2 *p, int i)
{
    return p[i].enabled;
}

inline unsigned char Gb(E *p, int i)
{
    return p[i].enabled;
}

template <class T> inline B2 &Gc(T &p, int i)
{
    return p[i];
}

template <class T> inline E &Gd(T &p, int i)
{
    return p[i];
}

struct S {
    int a;
    List<S *> l;
    List<S *>::iterator i1, i2;
    int parent;
    Arr<B2, 8> flags;
    Arr<E, 2> e;
    unsigned char done, updated;
    char p36[0xE];
    virtual ~S();
    virtual void v1();
    virtual void v2();

    inline bool On(int k, int id)
    {
        B2 *p = &flags[0];
        E *q = &e[0];
        return p[id].enabled && q[k].enabled;
    }

    static inline void operator delete(void *p) { Mem_Free(p); }
};

extern "C" void Task_RunPriority(S *s, int k, int id)
{
    if (s->flags[id].enabled && s->e[k].enabled) {
        if (s->e[k].active && s->e[k].priority == id) {
            switch (k) {
            case 0:
                if (!s->done)
                    s->v1();
                s->updated = 1;
                break;
            case 1:
                if (s->updated && !s->done)
                    s->v2();
                break;
            }
        }
        if (s->l.size()) {
            List<S *>::iterator &cur = s->i1;
            cur = s->l.begin();
            while (cur != s->l.end()) {
                List<S *>::iterator it = cur;
                S *t = *cur;
                if (t->On(k, id))
                    Task_RunPriority(t, k, id);
                if (!s->l.size())
                    break;
                if (cur == s->l.end())
                    break;
                if (cur == it)
                    ++cur;
                if (t->done)
                    delete t;
            }
            cur = s->l.end();
        }
    }
}
