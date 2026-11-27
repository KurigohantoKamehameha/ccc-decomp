/* 0x088DB3B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct D { int f[4]; };
struct N { struct D *data; struct N *next; };
extern "C" struct N D_08B64DF8;
extern "C" struct D *func_088DB3B4(int k){ for (struct N *n = D_08B64DF8.next; n != &D_08B64DF8; n = n->next) { struct D *d = n->data; if (d->f[2] == k) return d; } return 0; }
