/* 0x088E1450 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Reads the header of a block file, then copies entry idx (func_088E14D0). */
struct R8 { int w[8]; };
extern "C" R8* func_088E1338(R8*);
extern "C" int func_088E13F8(void*, R8*);
extern "C" int func_088E14D0(void*, R8*, void*, int);
extern "C" int func_088E1450(void* a, void* out, int idx){ R8 r; func_088E1338(&r); if (!func_088E13F8(a, &r)) return 0; return func_088E14D0(a, &r, out, idx); }
