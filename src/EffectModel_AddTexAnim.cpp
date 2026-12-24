#include "game/effect_model.h"
#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08A1F760[1];
extern "C" void UvAnimData_Ctor(void *);
extern "C" void UvAnimData_Relocate(void *);
extern "C" void Model_SetUvAnim(void *, void *);

inline void *operator new(unsigned, void *p)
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

extern "C" bool EffectModel_AddTexAnim(EffectModel *effectModel, int id, int unused, int *out, bool hi)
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
        UvAnimData_Relocate((T *)effectModel->uvAnim);
        ((T *)effectModel->uvAnim)->index = 1;
        Model_SetUvAnim(effectModel->model, ((T *)effectModel->uvAnim));
        if (out)
            *out = ((T *)effectModel->uvAnim)->index;
        return true;
    }
    return 0;
}
