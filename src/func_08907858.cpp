//FLAGS:-O2 -Xc=cp -Xsched=1
/* 0x08907858 — matches SNC 1.2.7503.0 -O2 -Xc=cp -Xsched=1.
 * Loads an animation (mode 4) into the holder and initialises it. */
struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" K* func_0890C820(void*, int, int, int, int, int);
extern "C" void func_08907910(R*);
extern "C" void func_08907858(R* r, void* src){ r->f0 = func_0890C820(src, 4, 0, -1, 0, 0); func_08907910(r); }
