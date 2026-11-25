/* 0x088A3A9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29AA0;
extern "C" char D_089B9F40[];
extern "C" int func_088B69F4(int);
extern "C" int func_08911DD8(int, int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_089A3694(int, void*, int);
extern "C" int func_088A3A9C(int p0){ func_088B69F4((p0 + 80)); func_08911DD8(D_08A29AA0, 0xD); func_088F06EC(0x266); func_088E5754(0x428); func_088E46E4(0x428); int r5 = func_089A3694((p0 + 496), (&D_089B9F40), 0); return r5; }
