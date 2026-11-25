/* 0x088DB1E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; int fC; S1* f10; };
extern "C" S1* func_088E1994(int);
extern "C" int func_088E418C(void*);
extern "C" void* func_088DB1E4(int p0){ S1* r0 = func_088E1994(0x1C); func_088E418C(((char*)r0 + 16)); r0->f10 = r0; r0->f0 = 0; r0->f4 = p0; r0->f8 = 0; r0->fC = 0; return r0; }
