#include "game/mission.h"

extern "C" void Mission_Finish(Mission *mission)
{
    mission->finished = 1;
}
