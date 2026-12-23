#include "game/dlist.h"

extern "C" void DList_InsertAfter(DListNode* l, DListNode* node){ node->prev = l; node->next = l->next; l->next->prev = node; l->next = node; }
