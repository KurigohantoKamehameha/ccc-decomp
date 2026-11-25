/* 0x0890E5E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Unlinks a node from a doubly linked list. */
struct N { N* prev; N* next; };
extern "C" void func_0890E5E8(N* n){ if (n->prev) n->prev->next = n->next; if (n->next) n->next->prev = n->prev; n->next = 0; n->prev = 0; }
