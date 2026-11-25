/* 0x088FB1C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (heap 3). */
extern "C" void func_088FB21C(void*);
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_088FB1C4(void* r, int flag){ if (r) { func_088FB21C(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }
