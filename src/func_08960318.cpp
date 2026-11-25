/* 0x08960318 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_22C300B[];
extern "C" int func_0895B300(void*);
extern "C" int func_0895B1B0(void*);
extern "C" void func_08960318(void){ int r0 = func_0895B300((&D_22C300B)); if (r0 != 0) { return; } func_0895B1B0((&D_22C300B)); return; }
