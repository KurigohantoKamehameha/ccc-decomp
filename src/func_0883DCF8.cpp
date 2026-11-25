/* 0x0883DCF8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int func_0890AD38(void*, int, int);
extern "C" int func_088FB5A0(int, void*);
extern "C" int func_0883DCF8(S1* p0, int p1){ if (p1 == 0) { return 0; } if (p0->f0 == 0) { return 0; } func_0890AD38(((char*)p0->f0 + 36), p1, p1); func_088FB5A0(p0->f0->f0, ((char*)p0->f0 + 36)); return 0x1; }
