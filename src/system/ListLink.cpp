#include "game/list_link_funcs.h"
#include "game/list_node.h"
#include "game/mem_funcs.h"

ListLink *ListLink_Ctor(ListLink *listLink)
{
    listLink->prev = 0;
    listLink->next = 0;
    return listLink;
}

void ListLink_Dtor(ObjFileEntry *objFileEntry, int flag)
{
    if (objFileEntry && (flag & 1))
        Mem_Free(objFileEntry);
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

void ListLink_InsertAfter(ListLink *listLink, ListLink *listLink2)
{
    if (listLink->next) {
        listLink->next->prev = listLink2;
        listLink2->next = listLink->next;
    }
    listLink->next = listLink2;
    listLink2->prev = listLink;
}

struct S1;

struct S1 {
    char pad0[0x8];
    int data;
};

void *ListLink_Init(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    ListLink_Ctor((ListLink *)p0Arg);
    p0->data = 0;
    return p0;
}

struct S {
    char pad[0x4];
    int v;
};

int ListLink_GetNext(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
