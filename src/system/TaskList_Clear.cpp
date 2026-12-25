#include "game/list_node.h"
#include "game/mem_funcs.h"
#include "game/task_list_funcs.h"

void TaskList_Clear(ListHead *listHead)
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
