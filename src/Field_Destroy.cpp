#include "game/field_funcs.h"

extern "C" int FieldScene_Destroy();

int Field_Destroy(void)
{
    return FieldScene_Destroy();
}
