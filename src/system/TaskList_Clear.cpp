#include "game/list_node.h"
#include "game/mem_funcs.h"
#include "game/task_list_funcs.h"

void TaskList_Clear(ListHead *listHead)
{
    struct ListNode *node = listHead->head->next;
    while (node != listHead->head) {
        struct ListNode *dead = node;
        node = node->next;
        if (dead)
            Mem_Free(dead);
    }
    struct ListNode *head = listHead->head;
    head->next = head;
    head->prev = head;
}
