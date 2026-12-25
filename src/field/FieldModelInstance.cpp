#include "game/field_model_instance_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

void FieldModelInstance_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Model_Dtor((Model *)p0, 0x2);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}

void *FieldModelInstance_Ctor(void *p, int b, int c, int d)
{
    Model_Ctor(p);
    return p;
}
