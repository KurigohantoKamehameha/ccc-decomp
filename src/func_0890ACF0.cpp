/* 0x0890ACF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Loads an animation (mode 0) into +0x1C and initialises. */
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" K* func_0890C820(void*, int, int, int, int, int);
extern "C" void func_0890B068(C*);
extern "C" void func_0890ACF0(C* c, void* src){ c->f1C = func_0890C820(src, 0, 0, -1, 0, 0); func_0890B068(c); }
