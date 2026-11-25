/* 0x088BCB9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08804A78(int, int);
extern "C" int func_088BCB9C(int p0, S1* p1){ int r0 = func_08804A78(p0, 0x2); if (r0 == 0) { return 0; } p1->f0 = r0; return 0x1; }
