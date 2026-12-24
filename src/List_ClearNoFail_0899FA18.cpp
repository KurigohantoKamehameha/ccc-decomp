#include "game/list_node.h"
#include "game/funcs.h"

extern "C" void List_ClearNoFail_0899FA18(struct ListHead *l)
{
    struct ListNode *n = l->head->next;
    while (n != l->head) {
        struct ListNode *d = n;
        n = n->next;
        if (d)
            Mem_Free(d);
    }
    struct ListNode *h = l->head;
    h->next = h;
    h->prev = h;
}
