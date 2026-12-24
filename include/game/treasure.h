#ifndef GAME_TREASURE_H
#define GAME_TREASURE_H

typedef struct TreasureEntry {
    short silent;
    short flagId;
    int valid;
    int itemKind;
    int itemId;
    int amount;
} TreasureEntry;

#endif
