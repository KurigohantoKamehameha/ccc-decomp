#include "game/addr.h"
#include "game/list_link_funcs.h"
#include "game/list_node.h"
#include "game/mem_funcs.h"

ListLink *ListLink_Ctor(ListLink *listLink)
{
    listLink->prev = 0;
    listLink->next = 0;
    return listLink;
}

void ListLink_Dtor(ListLink *listLink, int flag)
{
    if (listLink && (flag & 1))
        Mem_Free(listLink);
}

void ListLink_Remove(ListLink *listLink)
{
    if (listLink->prev)
        listLink->prev->next = listLink->next;
    if (listLink->next)
        listLink->next->prev = listLink->prev;
    listLink->next = 0;
    listLink->prev = 0;
}

void ListLink_InsertAfter(ListLink *listLink, ListLink *added)
{
    if (listLink->next) {
        listLink->next->prev = added;
        added->next = listLink->next;
    }
    listLink->next = added;
    added->prev = listLink;
}

struct S1;

struct S1 {
    char pad0[0x8];
    int data;
};

void *ListLink_Init(void *linkArg)
{
    S1 *link = (S1 *)linkArg;
    ListLink_Ctor((ListLink *)linkArg);
    link->data = 0;
    return link;
}

struct S {
    char pad[0x4];
    int next;
};

Addr ListLink_GetNext(void *linkArg)
{
    S *link = (S *)linkArg;
    return link->next;
}
