/* 0x08872D70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x200]; int f200; int f204; int f208; };
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_08872D70(S1* p0){ p0->f200 = -1; p0->f204 = -1; p0->f208 = 0; func_0898D2BC(p0, 0, 0x80); func_0898D2BC((S1*)((char*)p0 + 128), 0, 0x80); func_0898D2BC((S1*)((char*)p0 + 256), 0, 0x80); func_0898D2BC((S1*)((char*)p0 + 384), 0, 0x80); return p0; }
