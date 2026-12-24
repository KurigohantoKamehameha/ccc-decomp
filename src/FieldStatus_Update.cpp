#include "game/field_status_funcs.h"

extern "C" int StatusList_Update();

void FieldStatus_Update(void)
{
    StatusList_Update();
}
