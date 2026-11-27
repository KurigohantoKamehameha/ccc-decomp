/* 0x0881E5A4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct R { int key; int a; int b; };
extern "C" struct R D_089AFA90[1];
extern "C" struct R *func_0881E5A4(int k){ struct R *p = D_089AFA90; for (unsigned i = 0; i < 13; i++, p++) if (k == p->key) return p; return 0; }
