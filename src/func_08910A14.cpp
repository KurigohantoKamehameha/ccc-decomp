/* 0x08910A14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Decrements counter i of D_08A29A88 if it is positive. */
extern "C" int D_08A29A88[];
extern "C" void func_08910A14(int i){ if (D_08A29A88[i] > 0) D_08A29A88[i]--; }
