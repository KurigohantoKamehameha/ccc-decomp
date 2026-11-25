/* 0x088DB440 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_088DEEB0(int);
extern "C" int func_088DB2B4(S1*);
extern "C" void func_088DB440(S1* p0){ if (!(p0 == 0)) { if (!(p0->f8 == 0)) { func_088DEEB0(p0->f8); } func_088DB2B4(p0); } return; }
