/* 0x0890A720 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (heap 3) of the motion holder. */
extern "C" void func_0890A778(void*);
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_0890A720(void* r, int flag){ if (r) { func_0890A778(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }
