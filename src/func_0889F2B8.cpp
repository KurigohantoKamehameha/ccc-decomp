/* 0x0889F2B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08A2DE70[];
extern "C" char D_089B9AC4[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9AAC[];
extern "C" int func_0889F4E0();
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0898C56C(void*, void*, void*, void*, int, void*);
extern "C" void* func_0889F2B8(void){ int r0 = func_0889F4E0(); if (r0 == 0) { return 0; } func_0898D2BC((&D_08A2DE70), 0, 0x80); func_0898C56C((&D_08A2DE70), (&D_089B9AC4), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9AAC)); return (&D_08A2DE70); }
