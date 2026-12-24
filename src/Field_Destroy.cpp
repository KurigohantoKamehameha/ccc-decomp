#include "game/field_funcs.h"

extern "C" int FieldScene_Destroy();

void Field_Destroy(void)
{
    FieldScene_Destroy();
}
