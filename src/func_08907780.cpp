//FLAGS:-O2 -Xc=cp -Xsched=1
/* 0x08907780 — matches SNC 1.2.7503.0 -O2 -Xc=cp -Xsched=1.
 * Deleting destructor (heap 3) of the animation holder. */
extern "C" void func_089077D8(void*);
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_08907780(void* r, int flag){ if (r) { func_089077D8(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }
