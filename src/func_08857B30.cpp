/* 0x08857B30 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x90C]; int f90C; };
extern "C" int func_088B69F4(void*);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_0883CB0C();
extern "C" int func_08857B30(S1* p0){ func_088B69F4(((char*)p0 + 864)); func_088F06EC(0x1F8); func_088E5754(0x7D2); func_088E46E4(0x7DA); int r4 = func_0883CB0C(); p0->f90C = -1; return r4; }
