/* 0x088F0638 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor. */
extern "C" void func_088E1B34(void*);
extern "C" void func_088F0638(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }
