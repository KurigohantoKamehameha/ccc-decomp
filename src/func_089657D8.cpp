/* 0x089657D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0[1]; };
extern "C" int D_08A2B600;
extern "C" S1* D_08A2B5F4;
extern "C" void func_089657D8(int p0, int p1){ if ((p1 < D_08A2B600) == 0) { return; } D_08A2B5F4->f0[p1] = p0; return; }
