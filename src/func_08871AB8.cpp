/* 0x08871AB8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B2BC0[];
extern "C" int func_089A029C(int, void*);
extern "C" int func_088B6B04(int);
extern "C" void func_08871AB8(int p0){ int r0 = func_089A029C((p0 + 176), (&D_089B2BC0)); if (r0 == 0) { return; } func_088B6B04((p0 + 80)); return; }
