#include "game/d_list_funcs.h"
#include "game/dlist.h"

void DList_Init(DListNode *dListNode)
{
    dListNode->data = 0;
    dListNode->next = dListNode;
    dListNode->prev = dListNode;
}

void DList_InsertAfter(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode->next;
    node->prev = dListNode;
    dListNode->next->prev = node;
    dListNode->next = node;
}

void DList_InsertBefore(DListNode *dListNode, DListNode *node)
{
    node->next = dListNode;
    node->prev = dListNode->prev;
    dListNode->prev->next = node;
    dListNode->prev = node;
}

void DList_Remove(DListNode *dListNode)
{
    dListNode->next->prev = dListNode->prev;
    dListNode->prev->next = dListNode->next;
    dListNode->prev = 0;
    dListNode->next = 0;
}

int DList_Count(DListNode *dListNode)
{
    int count = 0;
    DListNode *node;
    for (node = dListNode->next; node != dListNode; node = node->next)
        count++;
    return count;
}
