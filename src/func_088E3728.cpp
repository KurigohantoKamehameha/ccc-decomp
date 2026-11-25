/* 0x088E3728 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets the 2D command buffer D_08AAF180. */
extern "C" int D_08AAF180[]; extern "C" int* D_08A29768; extern "C" void func_088E3760(int*);
extern "C" void func_088E3728(void){ int* b = D_08AAF180; func_088E3760(b); D_08A29768 = b; b[0] = 0; }
