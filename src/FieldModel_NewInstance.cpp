#include "game/funcs.h"
extern "C" void Model_Ctor(void *);
extern "C" void Model_InitFrom(void *, void *, int, int);
extern "C" void Model_CopyAnims(void *, void *);
extern "C" void Model_PlayMotion(void *, int, int, int, int, float);
extern "C" char D_089BDAE0[1];

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct T {
    char pad[0x88];
    int motionCount;

    T() { Model_Ctor(this); }
};

extern "C" void *FieldModel_NewInstance(int **arg0)
{
    T *p = new (Heap_NewOrFail(Heap_Get(3), 0x230, 0x23, 0x10, D_089BDAE0, 0x9D)) T;
    Model_InitFrom(p, *arg0, **arg0, 0);
    Model_CopyAnims(p, *arg0);
    if (p->motionCount)
        Model_PlayMotion(p, 0, 0, 1, 0, 0.0f);
    return p;
}
