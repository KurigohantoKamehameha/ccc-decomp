#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/mission_funcs.h"

void Mission_Draw(Mission *mission)
{
    Layout_Draw(&mission->layout);
}
