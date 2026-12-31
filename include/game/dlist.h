#ifndef GAME_DLIST_H
#define GAME_DLIST_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct DListNode {
    REF(void) data;
    REF(struct DListNode) next;
    REF(struct DListNode) prev;
} DListNode;

#endif
