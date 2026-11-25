/* 0x08878B34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B52D0[];
extern "C" int func_088B69F4(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_089A09FC(int, void*, int);
extern "C" int func_08878B34(int p0){ func_088B69F4((p0 + 80)); func_088E5754(0x438); func_088E46E4(0x438); int r3 = func_089A09FC((p0 + 176), (&D_089B52D0), 0); return r3; }
