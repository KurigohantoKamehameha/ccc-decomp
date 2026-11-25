/* 0x08897ACC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1E0]; unsigned char f1E0; unsigned char f1E1; };
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_08897ACC(S1* p0){ p0->f1E0 = 0; p0->f1E1 = 0; func_0898D2BC(p0, 0, 0x1E0); return p0; }
