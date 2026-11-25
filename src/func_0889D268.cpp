/* 0x0889D268 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x30]; int f30; };
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_0889D268(S1* p0){ p0->f30 = -1; func_0898D2BC(p0, 0, 0x30); func_0898D2BC((S1*)((char*)p0 + 52), 0, 0x2C); return p0; }
