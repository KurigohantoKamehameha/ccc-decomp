#include "game/list_node.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"

void List_ClearNoFail_0899F358(ListHead *listHead)
{
    struct ListNode *n = listHead->head->next;
    while (n != listHead->head) {
        struct ListNode *d = n;
        n = n->next;
        if (d)
            Mem_Free(d);
    }
    struct ListNode *h = listHead->head;
    h->next = h;
    h->prev = h;
}
