/* 0x08898B40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x324]; int f324; };
extern "C" char D_08A2DB30[];
extern "C" char D_089B8B54[];
extern "C" char D_089B8B60[];
extern "C" int func_08898CCC(S1*, int);
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0898C56C(void*, void*, void*, int);
extern "C" void* func_08898B40(S1* p0){ int r0 = func_08898CCC(p0, p0->f324); if (r0 == 0) { return 0; } func_0898D2BC((&D_08A2DB30), 0, 0x40); func_0898C56C((&D_08A2DB30), (&D_089B8B54), (&D_089B8B60), r0); return (&D_08A2DB30); }
