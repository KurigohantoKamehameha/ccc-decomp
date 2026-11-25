/* 0x088899EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA4]; int fA4; };
extern "C" int func_088B9680(void*, int);
extern "C" void func_088899EC(S1* p0){ if (!((p0->fA4 & 0x1) != 0)) { func_088B9680(((char*)p0 + 80), (p0->fA4 & 0x1)); } return; }
