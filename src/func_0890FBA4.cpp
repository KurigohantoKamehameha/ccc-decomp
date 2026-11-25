/* 0x0890FBA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True when two angles differ by more than the tolerance. */
extern "C" unsigned char func_0890FB68(float, float, float);
extern "C" unsigned char func_0890FBA4(float a, float b, float tol){ return !func_0890FB68(a, b, tol); }
