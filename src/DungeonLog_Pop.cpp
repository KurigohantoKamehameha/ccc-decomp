#include "game/dungeon_hud.h"
#include "game/dungeon_log_funcs.h"
#include "game/event_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_funcs.h"

extern "C" {
int DungeonLog_Pop(DungeonHud *dungeonHud)
{
    int i;
    if (!dungeonHud->logCount)
        return 0;
    i = (dungeonHud->logWrite - dungeonHud->logCount) & 31;
    if (dungeonHud->logTimes[i] == -3 && Event_IsActive())
        return 0;
    if (dungeonHud->logSpeakers[i] == -1) {
        strcpy(dungeonHud->lines[dungeonHud->lineIndex], dungeonHud->logText[i]);
        dungeonHud->lineIndex = (dungeonHud->lineIndex + 1) & 1;
        dungeonHud->lineCount++;
        dungeonHud->lineCount = dungeonHud->lineCount < 4 ? dungeonHud->lineCount : 3;
    } else {
        dungeonHud->lineIndex = 0;
        dungeonHud->lineCount = 1;
        strcpy(dungeonHud->lines[0], dungeonHud->logText[i]);
    }
    dungeonHud->lineSpeaker = dungeonHud->logSpeakers[i];
    dungeonHud->lineFace = dungeonHud->logFaces[i];
    DungeonLog_SetCharaFace(dungeonHud, dungeonHud->lineSpeaker, dungeonHud->lineFace);
    dungeonHud->lineTime = dungeonHud->logTimes[i];
    dungeonHud->lineTimer = -1;
    dungeonHud->lineVoice = Save_SelectByPlayer(dungeonHud->logVoices[i]);
    dungeonHud->logCount--;
    return 1;
}
}
