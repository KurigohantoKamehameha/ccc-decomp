#ifndef GAME_EVENT_RES_H
#define GAME_EVENT_RES_H

#include "game/vec.h"

#include "game/event_file.h"

typedef struct EventRes {
    EventFile files[15];
    EventFile files2[15];
    EventFile files3[15];
    EventMemory memories[15];
    EventHandle handles[15];
    EventHandle camBanks[20];
    EventHandle textures[15];
    char pad2134[0xC];
    EventTexture textureBanks[10];
    EventMotionPak motionPaks[15];
    EventModelEntry models[10];
    EventPicture pictures[15];
    EventHandle f2B40[10];
    EventHandle actors[10];
    char f2BE0[240];
    int handleCount;
    int camBankCount;
    int textureCount;
    int textureBankCount;
    int motionPakCount;
    int modelCount;
    int pictureCount;
    int f2CEC;
    int actorCount;
    int f2CF4;
    unsigned char ready;
    char pad2CF9[0x7];
} EventRes;

#endif
