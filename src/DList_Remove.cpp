#include "game/dlist.h"

extern "C" void DList_Remove(DListNode* n){ n->prev->next = n->next; n->next->prev = n->prev; n->next = 0; n->prev = 0; }
