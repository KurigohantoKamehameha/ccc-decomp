#include "game/field_status_funcs.h"

extern "C" int StatusList_Destroy();

void FieldStatus_Exit(void)
{
    StatusList_Destroy();
}
