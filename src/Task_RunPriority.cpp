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

struct Task {
    int a;
    List<Task *> l;
    List<Task *>::iterator i1, i2;
    int parent;
    Arr<B2, 8> flags;
    Arr<E, 2> e;
    unsigned char done, updated;
    char p36[0xE];
    virtual ~Task();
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

extern "C" void Task_RunPriority(Task *task, int k, int id)
{
    if (task->flags[id].enabled && task->e[k].enabled) {
        if (task->e[k].active && task->e[k].priority == id) {
            switch (k) {
            case 0:
                if (!task->done)
                    task->v1();
                task->updated = 1;
                break;
            case 1:
                if (task->updated && !task->done)
                    task->v2();
                break;
            }
        }
        if (task->l.size()) {
            List<Task *>::iterator &cur = task->i1;
            cur = task->l.begin();
            while (cur != task->l.end()) {
                List<Task *>::iterator it = cur;
                Task *t = *cur;
                if (t->On(k, id))
                    Task_RunPriority(t, k, id);
                if (!task->l.size())
                    break;
                if (cur == task->l.end())
                    break;
                if (cur == it)
                    ++cur;
                if (t->done)
                    delete t;
            }
            cur = task->l.end();
        }
    }
}
