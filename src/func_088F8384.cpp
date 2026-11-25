/* 0x088F8384 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets element i of the int array at +8. */
struct O { int a, b; int* f8; };
extern "C" void func_088F8384(O* o, int i, int v){ o->f8[i] = v; }
