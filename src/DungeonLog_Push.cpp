#include "game/dungeon_hud.h"
#include "game/dungeon_log_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void DungeonLog_Push(DungeonHud *dungeonHud, int p1, const char *p2, int z3, int a4, int p5, int arg6, int arg7)
{
    int idx = dungeonHud->logWrite;
    dungeonHud->logSpeakers[idx] = p1;
    dungeonHud->logFaces[idx] = p5;
    strcpy(dungeonHud->logText[idx], p2);
    idx = dungeonHud->logWrite;
    dungeonHud->logVoices[idx] = z3;
    dungeonHud->logTimes[idx] = ((a4 & z3) == -1) ? 0x5A : a4;
    {
        int next = idx + 1;
        dungeonHud->logCount++;
        dungeonHud->logWrite = next & 0x1F;
    }
}
}
