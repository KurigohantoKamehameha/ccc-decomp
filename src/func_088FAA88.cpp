/* 0x088FAA88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (heap 3) of the resource holder. */
struct R { void* f0; };
extern "C" void func_088FAAE0(R*);
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_088FAA88(R* r, int flag){ if (r) { func_088FAAE0(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }
