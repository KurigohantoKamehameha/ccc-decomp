/* 0x0887BD88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_0887BD88(S1* p0){ func_0898D2BC(p0, 0, 0x5EC); p0->f0 = -1; return p0; }
