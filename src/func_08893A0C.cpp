/* 0x08893A0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC4]; unsigned char fC4; };
extern "C" int func_088B6B50(void*, int, int, int);
extern "C" int func_08893A0C(S1* p0){ int r0 = func_088B6B50(((char*)p0 + 80), 0x13, 0x1, 0); p0->fC4 = 0; return r0; }
