/* 0x08960354 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_22C300B[];
extern "C" int func_0895B300(void*);
extern "C" int func_08954C44(int);
extern "C" void func_08960354(void){ int r0 = func_0895B300((&D_22C300B)); if (r0 == 0) { return; } func_08954C44(r0); return; }
