#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/heap_funcs.h"
#include "game/motion_funcs.h"
#include "game/effect_model_globals.h"

extern "C" {
struct Anim;
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct Anim {
    void *data;
    int index;
    int f08, f0C;

    Anim() { Motion_Ctor((Motion *)this); }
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
            Motion_Ctor((Motion *)a);
            c = a;
        }
        a = c;
    }
    if (a && data) {
        a->data = data;
        Motion_Relocate((Motion *)a);
        a->index = 0;
        if (out)
            *out = a->index;
        effectModel->motion = a;
        return 1;
    }
    return 0;
}
