/* 0x0889F474 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08A2DFF0[];
extern "C" char D_089B9AF4[];
extern "C" char D_089B9A70[];
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0898C56C(void*, void*, void*);
extern "C" void* func_0889F474(int p0, int p1){ if (p1 != 0x8) { return 0; } func_0898D2BC((&D_08A2DFF0), 0, 0x80); func_0898C56C((&D_08A2DFF0), (&D_089B9AF4), (&D_089B9A70)); return (&D_08A2DFF0); }
