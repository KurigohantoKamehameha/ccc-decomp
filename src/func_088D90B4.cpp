/* 0x088D90B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C0]; int f1C0; };
extern "C" int func_088D72FC(int, int, int, int);
extern "C" int func_088D7500(int);
extern "C" int func_088D90B4(S1* p0, int p1, int p2){ func_088D72FC(p0->f1C0, p1, p2, 0); int r1 = func_088D7500(p0->f1C0); return r1; }
