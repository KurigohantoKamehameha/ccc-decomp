#include "game/effect.h"
#include "game/effect_funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct EffectList {
    Effect *arr;
    int n;
    int used;
};

extern "C" void EffectList_Delete(EffectList *effectList, Effect *e)
{
    int i;
    if (effectList == 0 || effectList->arr == 0 || e == 0)
        return;
    for (i = 0; i < effectList->n; i++) {
        if (&effectList->arr[i] == e) {
            R<EffectList> r(effectList);
            Effect_Release(&effectList->arr[i]);
            int z = 0;
            int k = r.p->used - 1;
            EffectList *q = r.p;
            q->used = k;
            if (k >= 0)
                z = k;
            q->used = z;
            return;
        }
    }
}
