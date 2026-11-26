/* 0x08948334 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int memcpy_fast(int, int, int);
extern "C" int func_08948334(S1* p0, int p1){ int r0 = memcpy_fast((p0->f4 + 576), p1, 0x40); return r0; }
