/* 0x088EE86C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Command: scissor to a rectangle (x0, y0, x1, y1); returns 1. */
struct R { int a, b; int x0, y0, x1, y1; };
extern "C" void sceGuScissor(int, int, int, int);
extern "C" int func_088EE86C(R* r){ sceGuScissor(r->x0, r->y0, r->x1 - r->x0, r->y1 - r->y0); return 1; }
