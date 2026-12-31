#ifndef GAME_LIST_NODE_H
#define GAME_LIST_NODE_H

#include "game/ref.h"

typedef struct ListNode {
    REF(struct ListNode) next;
    REF(struct ListNode) prev;
} ListNode;

typedef struct ListHead {
    REF(ListNode) head;
} ListHead;

typedef struct ListLink {
    REF(struct ListLink) prev;
    REF(struct ListLink) next;
} ListLink;

#endif
