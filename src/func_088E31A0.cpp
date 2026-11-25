/* 0x088E31A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets three GU values and caches them in D_08A2973C/40/44. */
extern "C" int D_08A2973C, D_08A29740, D_08A29744;
extern "C" void func_08996DD4(int);
extern "C" void func_08996DF8(int);
extern "C" void func_08996DE8(int);
extern "C" void func_088E31A0(int a, int b, int c){ func_08996DD4(a); D_08A2973C = a; func_08996DF8(b); D_08A29740 = b; func_08996DE8(c); D_08A29744 = c; }
