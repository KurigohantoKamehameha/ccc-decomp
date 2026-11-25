/* 0x088E41B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Intrusive list: insert node after l. */
struct L { int n; L* prev; L* next; };
extern "C" void func_088E41B8(L* l, L* node){ node->prev = l; node->next = l->next; l->next->prev = node; l->next = node; }
