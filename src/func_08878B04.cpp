/* 0x08878B04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC0]; int fC0; };
extern "C" char D_089B52C8[];
extern "C" int func_089A09FC(void*, void*, int);
extern "C" void func_08878B04(S1* p0){ if (!(p0->fC0 != 0)) { func_089A09FC(((char*)p0 + 176), (&D_089B52C8), 0); } return; }
