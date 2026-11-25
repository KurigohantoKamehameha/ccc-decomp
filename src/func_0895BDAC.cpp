/* 0x0895BDAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B6CD40[];
extern "C" char D_08B6CD78[];
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0893CB6C();
extern "C" int func_0895BDAC(void){ func_0898D2BC((&D_08B6CD40), 0, 0x38); func_0898D2BC((&D_08B6CD78), 0, 0x48); int r2 = func_0893CB6C(); return r2; }
