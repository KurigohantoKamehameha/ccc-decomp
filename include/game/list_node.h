#ifndef GAME_LIST_NODE_H
#define GAME_LIST_NODE_H

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct ListHead {
    ListNode *head;
} ListHead;

typedef struct ListLink {
    struct ListLink *prev;
    struct ListLink *next;
} ListLink;

#endif
