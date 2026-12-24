#include "game/list_node.h"
#include "game/list_link_funcs.h"

void ListLink_Remove(ListLink *listLink)
{
    if (listLink->prev)
        listLink->prev->next = listLink->next;
    if (listLink->next)
        listLink->next->prev = listLink->prev;
    listLink->next = 0;
    listLink->prev = 0;
}
