/* 0x088E41D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Intrusive list: unlink node. */
struct L { int n; L* prev; L* next; };
extern "C" void func_088E41D0(L* n){ n->prev->next = n->next; n->next->prev = n->prev; n->next = 0; n->prev = 0; }
