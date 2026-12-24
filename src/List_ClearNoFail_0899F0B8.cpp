#include "game/list_node.h"
#include "game/funcs.h"

extern "C" void List_ClearNoFail_0899F0B8(ListHead *listHead)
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
