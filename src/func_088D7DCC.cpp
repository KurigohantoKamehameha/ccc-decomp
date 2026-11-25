/* 0x088D7DCC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C0]; int f1C0; };
extern "C" int func_0895B23C();
extern "C" int func_088DA618(int, int);
extern "C" int func_088D6278(int);
extern "C" int func_088D7DCC(S1* p0){ func_0895B23C(); func_088DA618(p0->f1C0, 0x1); int r2 = func_088D6278(p0->f1C0); return r2; }
