/* 0x0887340C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B4CC0[];
extern "C" int func_089A0544(int, void*);
extern "C" int func_088B9680(int);
extern "C" void func_0887340C(int p0){ int r0 = func_089A0544((p0 + 160), (&D_089B4CC0)); if (r0 == 0) { return; } func_088B9680((p0 + 80)); return; }
