#include "game/dungeon_hud.h"
#include "game/dungeon_log_funcs.h"

void DungeonLog_Clear(DungeonHud *dungeonHud)
{
    dungeonHud->logWrite = 0;
    dungeonHud->logLineTime = 0;
    dungeonHud->lineVisible = 0;
    dungeonHud->logCount = 0;
    dungeonHud->lineSpeaker = 0;
    dungeonHud->lineIndex = 0;
    dungeonHud->lineCount = 0;
    dungeonHud->lineTime = -1;
    dungeonHud->lineTimer = -1;
}
