/* 0x088055E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; char pad4[0x4]; int f8; };
extern "C" int func_088054F8(int, S1*, void*);
extern "C" void func_088055E8(S1* p0, int p1){ if (!(p0->f0 != 0)) { func_088054F8(p1, p0, ((char*)p0 + 4)); p0->f8 = (p0->f8 | 0x1); } return; }
