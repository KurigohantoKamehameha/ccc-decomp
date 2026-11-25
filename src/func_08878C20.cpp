/* 0x08878C20 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B52B8[];
extern "C" char D_089B52C0[];
extern "C" int func_089A0AE4(int, void*);
extern "C" int func_089A09FC(int, void*, int);
extern "C" void func_08878C20(int p0){ int r0 = func_089A0AE4((p0 + 176), (&D_089B52B8)); if (r0 == 0) { return; } func_089A09FC((p0 + 176), (&D_089B52C0), 0); return; }
