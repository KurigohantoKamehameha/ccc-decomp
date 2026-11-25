/* 0x088EE3E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Texture filter: linear. */
extern "C" void sceGuTexFilter(int, int);
extern "C" void func_088EE3E4(void){ sceGuTexFilter(1, 1); }
