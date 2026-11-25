/* 0x088F03BC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets a 4-word record (id -1). */
extern "C" void func_088F03BC(int* p){ if (p) { p[0] = -1; p[1] = 0; p[2] = 0; p[3] = 0; } }
