#ifndef GAME_DUNGEON_HUD_H
#define GAME_DUNGEON_HUD_H

#include "game/vec.h"

typedef struct DungeonHud {
    char pad0[0x44];
    void *vtable;
    void *statusMob;
    void *logMob;
    char pad50[0x100];
    int minimapFlags;
    char pad154[0x8];
    unsigned int flags;
    char pad160[0x10];
    char logText[32][129];
    int logSpeakers[32];
    int logFaces[32];
    int logTimes[32];
    int logVoices[32];
    int logWrite;
    int logLineTime;
    int logCount;
    int lineTime;
    int lineTimer;
    int lineVisible;
    int lineSpeaker;
    int lineFace;
    int lineIndex;
    int lineCount;
    int lineVoice;
    char lines[2][129];
    char pad14BE[0x2];
    char messagePopup[280];
    int shownMessageId;
    char pad15DC[0x14];
    char message[32][129];
    int messageIds[32];
    int currentMessageId;
    int messageWrite;
    int messageTimer;
    int messageCount;
    int messageTime;
    int state;
    char pad26A8[0x4];
    int messageSide;
    char currentMessage[129];
    char pad2731[0x7];
    unsigned char visible;
    char pad2739[0x7];
} DungeonHud;

#endif
