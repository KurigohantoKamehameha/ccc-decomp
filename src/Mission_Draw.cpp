#include "game/funcs.h"
#include "game/protos.h"
#include "game/mission.h"

extern "C" void Mission_Draw(Mission *mission)
{
    Layout_Draw(((char *)&mission->layout));
}
