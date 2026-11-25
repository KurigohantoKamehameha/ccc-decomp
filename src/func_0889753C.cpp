/* 0x0889753C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B89D8[];
extern "C" int func_088B69F4(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_089A28EC(int, void*, int);
extern "C" int func_0889753C(int p0){ func_088B69F4((p0 + 80)); func_088F06EC(0x192); func_088E5754(0x443); func_088E46E4(0x443); int r4 = func_089A28EC((p0 + 176), (&D_089B89D8), 0); return r4; }
