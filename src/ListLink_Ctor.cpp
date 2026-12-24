#include "game/list_node.h"

extern "C" ListLink *ListLink_Ctor(ListLink *listLink)
{
    listLink->prev = 0;
    listLink->next = 0;
    return listLink;
}
