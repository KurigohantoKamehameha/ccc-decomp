#include "game/funcs.h"
#include "game/protos.h"
#include "game/day_end.h"

extern "C" void DayEnd_Draw(DayEnd *dayEnd)
{
    Layout_Draw(((char *)&dayEnd->layout));
}
