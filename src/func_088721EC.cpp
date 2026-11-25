/* 0x088721EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5C]; int f5C; };
extern "C" int func_0890F1EC(S1*, int);
extern "C" int func_088721EC(S1* p0){ p0->f5C = 0; int r0 = func_0890F1EC(p0, 0); return r0; }
