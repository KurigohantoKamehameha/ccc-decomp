/* 0x0895CAFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; char pad4[0x3800]; int f3804; };
extern "C" int func_0898D2BC(void*, int, int);
extern "C" void* func_0895CAFC(S1* p0){ p0->f0 = 0; p0->f3804 = 0; func_0898D2BC(((char*)p0 + 4), 0, 0x1800); func_0898D2BC(((char*)p0 + 6148), 0, 0x2000); return p0; }
