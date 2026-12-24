#include "game/field_trigger_funcs.h"

extern "C" int AreaTrigger_Reset();

void FieldTrigger_Reset(void)
{
    AreaTrigger_Reset();
}
