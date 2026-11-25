/* 0x088E419C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Intrusive list: append node at the tail. */
struct L { int n; L* prev; L* next; };
extern "C" void func_088E419C(L* l, L* node){ node->prev = l->prev; node->next = l; l->prev->next = node; l->prev = node; }
