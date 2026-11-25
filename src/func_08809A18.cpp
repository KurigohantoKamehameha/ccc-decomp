/* 0x08809A18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA60]; float fA60; };
extern "C" int func_088FCFEC(void*);
extern "C" int func_08809A18(S1* p0, float x0){ p0->fA60 = x0; int r0 = func_088FCFEC(((char*)p0 + 1008)); return r0; }
