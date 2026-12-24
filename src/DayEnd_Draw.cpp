#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/layout_funcs.h"

void DayEnd_Draw(DayEnd *dayEnd)
{
    Layout_Draw(&dayEnd->layout);
}
