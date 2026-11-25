/* 0x088F06EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Looks up an object and, if found, releases it (func_088F0664). */
extern "C" void* func_088F03DC(int);
extern "C" void func_088F0664(void*);
extern "C" void func_088F06EC(int x){ void* p = func_088F03DC(x); if (p) func_088F0664(p); }
