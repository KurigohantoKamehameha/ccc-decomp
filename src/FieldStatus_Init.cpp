#include "game/field_status_funcs.h"

extern "C" int StatusList_Create();

void FieldStatus_Init(void)
{
    StatusList_Create();
}
