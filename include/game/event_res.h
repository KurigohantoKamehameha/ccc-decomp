#ifndef GAME_EVENT_RES_H
#define GAME_EVENT_RES_H

#include "game/vec.h"

#include "game/event_file.h"

typedef struct EventRes {
    EventFile files[15];
    EventFile files2[15];
    EventFile files3[15];
    EventPakName pakNames[15];
    EventHandle paks[15];
    EventHandle soundBanks[20];
    EventHandle textures[15];
    char pad2134[0xC];
    EventPicture pictures[10];
    EventEffectFile effectFiles[15];
    EventModelEntry models[10];
    EventMotion motions[15];
    EventHandle camBanks[10];
    EventHandle actors[10];
    EventMotionStart motionStarts[15];
    int pakCount;
    int soundBankCount;
    int textureCount;
    int pictureCount;
    int effectFileCount;
    int modelCount;
    int motionCount;
    int camBankCount;
    int actorCount;
    int motionStartCount;
    unsigned char ready;
    char pad2CF9[0x7];
} EventRes;

#endif
