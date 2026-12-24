#ifndef GAME_STATUS_LIST_H
#define GAME_STATUS_LIST_H

#include "game/dlist.h"

typedef struct FieldStatus {
    int kind;
    int charaMsg;
    int count;
    int flags;
    int timer;
    DListNode node;
} FieldStatus;

#endif
