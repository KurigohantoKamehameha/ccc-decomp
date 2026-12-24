#include "game/list_node.h"
#include "game/list_link_funcs.h"

void ListLink_InsertAfter(ListLink *listLink, ListLink *listLink2)
{
    if (listLink->next) {
        listLink->next->prev = listLink2;
        listLink2->next = listLink->next;
    }
    listLink->next = listLink2;
    listLink2->prev = listLink;
}
