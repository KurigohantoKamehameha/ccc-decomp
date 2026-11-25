/* 0x088D92C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; char pad4[0x1BC]; int f1C0; };
extern "C" int func_088D7754(int);
extern "C" int func_088D92C0(S1* p0){ int r0 = func_088D7754(p0->f1C0); if (r0 == 0) { return r0; } p0->f0 = 0x2; return r0; }
