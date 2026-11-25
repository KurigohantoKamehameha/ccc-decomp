/* 0x089091E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (trivial). */
extern "C" void func_088E1B34(void*);
extern "C" void func_089091E4(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }
