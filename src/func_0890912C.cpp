/* 0x0890912C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (trivial). */
extern "C" void func_088E1B34(void*);
extern "C" void func_0890912C(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }
