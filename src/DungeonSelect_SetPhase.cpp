#include "game/dungeon_select.h"

extern "C" void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int x)
{
    dungeonSelect->phase = x;
}
