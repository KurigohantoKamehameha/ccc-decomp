/* 0x08953300 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x18]; int f18; unsigned short f1C; };
extern "C" int func_089531F8(S1*, int);
extern "C" void func_08953300(S1* p0){ if ((p0->f18 & 0x1) == 0) { return; } if (p0->f1C > 0) { return; } func_089531F8(p0, p0->f1C); return; }
