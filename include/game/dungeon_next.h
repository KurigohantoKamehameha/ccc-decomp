#ifndef GAME_DUNGEON_NEXT_H
#define GAME_DUNGEON_NEXT_H

#include "game/layout.h"
#include "game/file_ref.h"

typedef struct DungeonNext {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    void *textData;
    unsigned int textSize;
    FileRef text;
    unsigned char visible;
    char padC5[0xB];
} DungeonNext;

#endif
