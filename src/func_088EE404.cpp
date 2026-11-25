/* 0x088EE404 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Texture filter: nearest. */
extern "C" void sceGuTexFilter(int, int);
extern "C" void func_088EE404(void){ sceGuTexFilter(0, 0); }
