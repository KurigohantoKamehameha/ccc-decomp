/* 0x088E3DE0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (releases the handle). */
struct H { int a, b; void* h; };
extern "C" void func_088E3E6C(H*); extern "C" void func_088E1B34(void*);
extern "C" void func_088E3DE0(H* h, int flag){ if (h) { func_088E3E6C(h); if (flag & 1) func_088E1B34(h); } }
