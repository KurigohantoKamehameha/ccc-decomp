/* 0x088D4CD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x144]; int f144; };
extern "C" char D_08A2E4B0[];
extern "C" char D_089BD55C[];
extern "C" char D_089BD56C[];
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0898C56C(void*, void*, void*, int);
extern "C" void* func_088D4CD8(S1* p0){ if (p0->f144 < 0) { return 0; } if ((p0->f144 < 9) == 0) { return 0; } func_0898D2BC((&D_08A2E4B0), 0, 0x80); func_0898C56C((&D_08A2E4B0), (&D_089BD55C), (&D_089BD56C), p0->f144); return (&D_08A2E4B0); }
