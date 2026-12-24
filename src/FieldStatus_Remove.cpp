#include "game/field_status_funcs.h"

extern "C" int StatusList_RemoveByKey(int);

void FieldStatus_Remove(int a)
{
    StatusList_RemoveByKey(a);
}
