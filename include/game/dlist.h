#ifndef GAME_DLIST_H
#define GAME_DLIST_H

#include "game/vec.h"

typedef struct DListNode {
    void *data;
    struct DListNode *prev;
    struct DListNode *next;
} DListNode;

#endif
