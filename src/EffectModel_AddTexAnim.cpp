#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/heap_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/effect_model_globals.h"

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct T {
    T() { UvAnimData_Ctor(this); }

    char p[0x1C];
    int data;
    int index;
    char q[0xC];
};

template <class X> struct R {
    X *p;

    R() {}

    R(X *q) : p(q) {}
};

bool EffectModel_AddTexAnim(EffectModel *effectModel, int id, int unused, int *out, bool hi)
{
    R<T> ra;
    R<T> rb;
    if (hi) {
        T *z = 0;
        rb.p = z;
        void *m = Heap_NewTaggedOrFail(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9E);
        T *res = rb.p;
        if (m)
            res = new (m) T;
        effectModel->uvAnim = (void *)res;
    } else {
        T *z = 0;
        ra.p = z;
        void *m = Heap_NewOrFail(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9D);
        T *res = ra.p;
        if (m)
            res = new (m) T;
        effectModel->uvAnim = (void *)res;
    }
    if (((T *)effectModel->uvAnim) && id) {
        ((T *)effectModel->uvAnim)->data = id;
        UvAnimData_Relocate((UvAnimData *)((T *)effectModel->uvAnim));
        ((T *)effectModel->uvAnim)->index = 1;
        Model_SetUvAnim((Model *)effectModel->model, (int *)((T *)effectModel->uvAnim));
        if (out)
            *out = ((T *)effectModel->uvAnim)->index;
        return true;
    }
    return 0;
}
