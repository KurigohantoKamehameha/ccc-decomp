/* 0x088E40FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * operator delete[] wrapper. */
extern "C" void func_088E1B68(void*);
extern "C" void func_088E40FC(void* p){ func_088E1B68(p); }
