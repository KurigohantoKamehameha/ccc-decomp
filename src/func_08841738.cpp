/* 0x08841738 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088FD444(void*);
extern "C" int func_08841738(S1* p0){ int ret = 0x1; if (!(p0->f0 == 0)) { int r0 = func_088FD444(((char*)p0->f0 + 1008)); ret = r0; } return ret; }
