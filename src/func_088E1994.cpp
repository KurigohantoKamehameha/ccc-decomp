/* 0x088E1994 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * operator new: allocates from heap 3 (16-byte aligned), tagged with the source file D_089BE000, line 157. */
extern "C" void* func_088E1918(int); extern "C" void* func_0890E784(void*, unsigned int, int, int, const char*, int); extern "C" const char D_089BE000[];
extern "C" void* func_088E1994(unsigned int size){ return func_0890E784(func_088E1918(3), size, 2, 0x10, D_089BE000, 0x9D); }
