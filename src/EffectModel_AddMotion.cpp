#include "game/effect_model.h"

extern "C" {
extern const char D_08A1F760[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
struct Anim;
void Motion_Ctor(Anim *);
void Motion_Relocate(Anim *);
int EffectModel_AddMotion(struct EffectModel *, void *, int, int *);
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct Anim {
    void *data;
    int index;
    int f08, f0C;

    Anim() { Motion_Ctor(this); }
};

template <class T> struct R {
    T *p;

    R() {}

    R(T *q) { p = q; }
};

int EffectModel_AddMotion(EffectModel *effectModel, void *data, int unused, int *out)
{
    Anim *z = 0;
    R<Anim> r(z);
    Anim *a = (Anim *)Heap_NewOrFail(Heap_Get(3), 0x10, 0x24, 0x10, D_08A1F760, 0x9D);
    {
        Anim *c = r.p;
        if (a) {
            Motion_Ctor(a);
            c = a;
        }
        a = c;
    }
    if (a && data) {
        a->data = data;
        Motion_Relocate(a);
        a->index = 0;
        if (out)
            *out = a->index;
        effectModel->motion = a;
        return 1;
    }
    return 0;
}
