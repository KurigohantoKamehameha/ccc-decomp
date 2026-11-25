/* 0x08948358 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int func_088FB404(int);
extern "C" int func_088FB4EC(int, int);
extern "C" int func_088FB654(int, int, int, int, int, float);
extern "C" int func_08948358(S1* p0){ func_088FB404(p0->f4); func_088FB4EC(p0->f4, p0->f8); int r2 = func_088FB654(p0->f4, 0, 0, 0x1, 0x1, 0.0f); return r2; }
