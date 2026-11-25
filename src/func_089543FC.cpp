/* 0x089543FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xD2]; unsigned char fD2; char padD3[0x5]; int fD8; };
extern "C" int func_08999D20(void*, int, int);
extern "C" int func_089543FC(S1* p0){ int r0 = func_08999D20(((char*)p0 + 146), -1, 0x40); p0->fD2 = 0; p0->fD8 = 0; return r0; }
