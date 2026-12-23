#include "game/dlist.h"

extern "C" int DList_Count(DListNode* l){ int n = 0; DListNode* p; for (p = l->prev; p != l; p = p->prev) n++; return n; }
