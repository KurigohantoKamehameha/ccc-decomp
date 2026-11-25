/* 0x088C0258 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29AA0;
extern "C" char D_089BBBE8[];
extern "C" int func_088B69F4(int);
extern "C" int func_08911DD8(int, int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_089A437C(int, void*, int);
extern "C" int func_088C0258(int p0){ func_088B69F4((p0 + 80)); func_08911DD8(D_08A29AA0, 0x7); func_088F06EC(0x271); func_088E5754(0x43D); func_088E46E4(0x43D); int r5 = func_089A437C((p0 + 176), (&D_089BBBE8), 0); return r5; }
