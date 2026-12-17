#ifndef GAME_PENDING_LIST_H
#define GAME_PENDING_LIST_H

#include "game/stl.h"

struct PendingList;

struct PendingEntry {
    int id;
    PendingList *owner;
    int first[2];
    int second[2];
    int third[2];
    int extra;
};

struct PendingList {
    char pad00[0x98];
    int current;
    char pad9C[0x4C];
    List<PendingEntry> entries;
};

#endif
