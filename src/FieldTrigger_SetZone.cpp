#include "game/field_trigger_funcs.h"

extern "C" int AreaTrigger_SetZone(int);

void FieldTrigger_SetZone(int a)
{
    AreaTrigger_SetZone(a);
}
