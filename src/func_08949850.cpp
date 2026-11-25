/* 0x08949850 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1A4]; int f1A4; int f1A8; char pad1AC[0x90]; short f23C; short f23E; short f240; short f242; };
extern "C" int func_08999D20(S1*, int, int);
extern "C" int func_08998B70(S1*);
extern "C" int func_08949850(S1* p0){ func_08999D20(p0, 0, 0x250); func_08998B70(p0); int r2 = func_08998B70((S1*)((char*)p0 + 64)); p0->f1A4 = 0; p0->f1A8 = 0; p0->f23C = 0; p0->f23E = -1; p0->f240 = -1; p0->f242 = -1; return r2; }
