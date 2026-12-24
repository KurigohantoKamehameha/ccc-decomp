#include "game/field_model_instance_funcs.h"
#include "game/model_funcs.h"

void *FieldModelInstance_Ctor(void *p, int b, int c, int d)
{
    Model_Ctor(p);
    return p;
}
