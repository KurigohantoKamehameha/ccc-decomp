#include "game/flag_funcs.h"
#include "game/flag_ranges.h"

void Flag_SetObject(int index, int enabled)
{
    Flag_Set(index + FLAGS_OBJECT, enabled);
}
