#include "game/field_trigger_funcs.h"

extern "C" int AreaTrigger_ClearCurrent();

void FieldTrigger_ClearCurrent(void)
{
    AreaTrigger_ClearCurrent();
}
