/* 0x088E418C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Intrusive list head init (count, prev, next). */
struct L { int n; L* prev; L* next; };
extern "C" void func_088E418C(L* l){ l->n = 0; l->prev = l; l->next = l; }
