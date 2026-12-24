#include "game/field_status_funcs.h"

extern "C" int StatusList_GetFlags();

int FieldStatus_GetFlags(void)
{
    return StatusList_GetFlags();
}
