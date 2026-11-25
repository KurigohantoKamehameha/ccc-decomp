/* 0x088E74FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Rotates the point (x, y) in place by angle t. */
extern "C" float func_08999448(float);
extern "C" float func_08999470(float);
extern "C" void func_088E74FC(float* x, float* y, float t){ float c = func_08999448(t); float s = func_08999470(t); float nx = *x * c - *y * s; float ny = *x * s + *y * c; *x = nx; *y = ny; }
