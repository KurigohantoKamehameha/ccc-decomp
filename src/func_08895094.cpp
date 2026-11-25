/* 0x08895094 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" int D_08A29AA0;
extern "C" int func_08912FF4(int, int);
extern "C" int func_08913094(int, int);
extern "C" int func_08895094(int p0, S1* p1){ func_08912FF4(D_08A29AA0, ((p1->f8 & 0xFF) & 0xFF)); int r1 = func_08913094(D_08A29AA0, ((p1->fC & 0xFF) & 0xFF)); return r1; }
