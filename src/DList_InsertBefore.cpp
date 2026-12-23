#include "game/dlist.h"

extern "C" void DList_InsertBefore(DListNode* l, DListNode* node){ node->prev = l->prev; node->next = l; l->prev->next = node; l->prev = node; }
