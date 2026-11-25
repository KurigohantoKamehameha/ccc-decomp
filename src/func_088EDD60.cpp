/* 0x088EDD60 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Initialises three object/mutex pairs. */
struct S { int w[4]; };
struct T { int w[3]; };
extern "C" S D_08B69B28, D_08B69B38, D_08B69B48;
extern "C" T D_08A297E0, D_08A297EC, D_08A297F8;
extern "C" void func_088E3DD4(S*);
extern "C" void func_08987F38(T*);
extern "C" void func_088EDD60(void){ func_088E3DD4(&D_08B69B28); func_08987F38(&D_08A297E0); func_088E3DD4(&D_08B69B38); func_08987F38(&D_08A297EC); func_088E3DD4(&D_08B69B48); func_08987F38(&D_08A297F8); }
