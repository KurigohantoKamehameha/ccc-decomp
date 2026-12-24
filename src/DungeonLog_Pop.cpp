#include "game/dungeon_hud.h"

extern "C" {
extern char *strcpy(char *, const char *);
extern int Event_IsActive(void);
extern void DungeonLog_SetCharaFace(DungeonHud *, int, int);
extern int Save_SelectByPlayer(int);

int DungeonLog_Pop(DungeonHud *m)
{
    int i;
    if (!m->logCount)
        return 0;
    i = (m->logWrite - m->logCount) & 31;
    if (m->logTimes[i] == -3 && Event_IsActive())
        return 0;
    if (m->logSpeakers[i] == -1) {
        strcpy(m->lines[m->lineIndex], m->logText[i]);
        m->lineIndex = (m->lineIndex + 1) & 1;
        m->lineCount++;
        m->lineCount = m->lineCount < 4 ? m->lineCount : 3;
    } else {
        m->lineIndex = 0;
        m->lineCount = 1;
        strcpy(m->lines[0], m->logText[i]);
    }
    m->lineSpeaker = m->logSpeakers[i];
    m->lineFace = m->logFaces[i];
    DungeonLog_SetCharaFace(m, m->lineSpeaker, m->lineFace);
    m->lineTime = m->logTimes[i];
    m->lineTimer = -1;
    m->lineVoice = Save_SelectByPlayer(m->logVoices[i]);
    m->logCount--;
    return 1;
}
}
