/* 0x088E32CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matrix stack pop: top of the 32-entry stack at D_08AAE900, or identity when empty, then applies it. */
struct M { float m[16]; };
extern "C" M D_08AAE900[];
extern "C" M* D_08A29724;
extern "C" void func_088E3204(M*);
extern "C" void func_08998B70(M*);
extern "C" void func_088E32CC(void){ if (D_08A29724 > D_08AAE900) { D_08A29724--; func_088E3204(D_08A29724); } else { M m; func_08998B70(&m); func_088E3204(&m); } }
