/* 0x088E1B34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * operator delete: frees into heap 3. */
extern "C" void* func_088E1918(int); extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_088E1B34(void* p){ func_0890E7CC(func_088E1918(3), p); }
