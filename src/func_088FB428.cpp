/* 0x088FB428 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Class operator new (heap 3, file D_089BE520, line 0x382). */
extern "C" char D_089BE520[];
extern "C" void* func_088E1918(int);
extern "C" void* func_0890E784(void*, unsigned int, int, int, const char*, int);
extern "C" void* func_088FB428(void* x, unsigned int size){ return func_0890E784(func_088E1918(3), size, 0x23, 0x10, D_089BE520, 0x382); }
