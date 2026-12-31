#ifndef GAME_NAME_REQUEST_H
#define GAME_NAME_REQUEST_H

#include "game/ref.h"

typedef struct NameRequest {
    int index;
    char last[12], first[12], nick[12];
    unsigned char x, y;
} NameRequest;

typedef struct NameScreen {
    char pad[0x2A8];
    char state[0x14];
    NameRequest request;
    char gap2E8[0x40];
    int first, last, nick;
    char gap334[0xC];
    unsigned char nextField;
} NameScreen;

extern REF(const char) g_NameEntryBlankChar;

#endif
