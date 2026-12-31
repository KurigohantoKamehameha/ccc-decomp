#include "game/addr.h"
#include "game/field_model_instance_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

void FieldModelInstance_Dtor(Addr instance, int flags)
{
    if (instance == 0) {
        return;
    }
    Model_Dtor((Model *)instance, 0x2);
    if ((flags & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)instance);
}

void *FieldModelInstance_Ctor(void *instance, int b, int c, int d)
{
    Model_Ctor(instance);
    return instance;
}
