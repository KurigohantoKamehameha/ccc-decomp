/* 0x08965804 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0[1]; };
extern "C" int D_08A2B600;
extern "C" S1* D_08A2B5F4;
extern "C" int func_08965804(int p0){ int ret; if ((p0 < D_08A2B600) == 0) { ret = 0x0; } else { ret = D_08A2B5F4->f0[p0]; } return ret; }
