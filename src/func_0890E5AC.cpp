/* 0x0890E5AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * List node constructor (prev = next = null). */
struct N { N* prev; N* next; };
extern "C" N* func_0890E5AC(N* n){ n->prev = 0; n->next = 0; return n; }
