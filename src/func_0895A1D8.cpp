/* 0x0895A1D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct KE { int x; int k; int a; int b; };
extern "C" struct KE D_08B6CB00[1];
extern "C" struct KE *func_0895A1D8(int k){ struct KE *e = D_08B6CB00; for (int i = 0; i < 36; i++, e++) { if (e->k == 0) continue; if (e->k == k) return e; } return 0; }
