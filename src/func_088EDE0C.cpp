/* 0x088EDE0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Clears flag bits. */
extern "C" unsigned int D_08A2980C;
extern "C" void func_088EDE0C(unsigned int m){ D_08A2980C &= ~m; }
