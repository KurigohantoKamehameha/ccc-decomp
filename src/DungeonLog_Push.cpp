#include "game/dungeon_hud.h"

extern "C" {
char *strcpy(char *, const char *);

void DungeonLog_Push(struct DungeonHud *o, int p1, const char *p2, int z3, int a4, int p5)
{
    int idx = o->logWrite;
    o->logSpeakers[idx] = p1;
    o->logFaces[idx] = p5;
    strcpy(o->logText[idx], p2);
    idx = o->logWrite;
    o->logVoices[idx] = z3;
    o->logTimes[idx] = ((a4 & z3) == -1) ? 0x5A : a4;
    {
        int next = idx + 1;
        o->logCount++;
        o->logWrite = next & 0x1F;
    }
}
}
