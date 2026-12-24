#include "game/list_node.h"
#include "game/list_link_funcs.h"

ListLink *ListLink_Ctor(ListLink *listLink)
{
    listLink->prev = 0;
    listLink->next = 0;
    return listLink;
}
