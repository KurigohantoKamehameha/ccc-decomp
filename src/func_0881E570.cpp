/* 0x0881E570 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct R { int key; int a; int b; };
extern "C" struct R D_089AF88C[1];
extern "C" struct R *func_0881E570(int k){ struct R *p = D_089AF88C; for (unsigned i = 0; i < 4; i++, p++) if (k == p->key) return p; return 0; }
