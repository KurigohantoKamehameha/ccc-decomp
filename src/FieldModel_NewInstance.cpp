#include "game/field_model_funcs.h"
#include "game/heap_funcs.h"
#include "game/model_funcs.h"
#include "game/field_model_globals.h"

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct T {
    char pad[0x88];
    int motionCount;

    T() { Model_Ctor(this); }
};

void *FieldModel_NewInstance(int **arg0)
{
    T *p = new (Heap_NewOrFail(Heap_Get(3), 0x230, 0x23, 0x10, D_089BDAE0, 0x9D)) T;
    Model_InitFrom((Model *)p, (Model *)*arg0, **arg0, 0);
    Model_CopyAnims((Model *)p, (Model *)*arg0);
    if (p->motionCount)
        Model_PlayMotion((Model *)p, 0, 0, 1, 0, 0.0f);
    return p;
}
