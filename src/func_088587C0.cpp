/* 0x088587C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x748]; int f748; };
extern "C" int func_088B6B04(void*, int);
extern "C" void func_088587C0(S1* p0){ if (!(p0->f748 == 0)) { func_088B6B04(((char*)p0 + 480), p0->f748); } return; }
