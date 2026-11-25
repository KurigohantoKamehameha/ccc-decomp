/* 0x089175AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S2;
struct S1 { char pad0[0x10]; S2* f10; int f14; };
struct S2 { int f0[1]; };
extern "C" int func_089175AC(S1* p0, int p1){ int ret = 0x0; p0->f10->f0[p0->f14] = p1; return ret; }
