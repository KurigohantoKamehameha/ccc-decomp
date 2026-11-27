/* 0x0881E868 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct N { int *data; struct N *next; };
extern "C" struct N D_08B64DE8;
extern "C" int *func_0881E868(int k){ for (struct N *n = D_08B64DE8.next; n != &D_08B64DE8; n = n->next) { int *d = n->data; if (*d == k) return d; } return 0; }
