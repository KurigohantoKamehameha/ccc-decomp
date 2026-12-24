#include "game/dungeon_hud.h"

extern "C" void DungeonLog_Clear(DungeonHud *p0)
{
    p0->logWrite = 0;
    p0->logLineTime = 0;
    p0->lineVisible = 0;
    p0->logCount = 0;
    p0->lineSpeaker = 0;
    p0->lineIndex = 0;
    p0->lineCount = 0;
    p0->lineTime = -1;
    p0->lineTimer = -1;
}
