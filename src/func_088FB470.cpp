/* 0x088FB470 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Class operator new, second variant (line 0x38F). */
extern "C" char D_089BE520[];
extern "C" void* func_088E1918(int);
extern "C" void* func_0890E7A8(void*, unsigned int, int, int, const char*, int);
extern "C" void* func_088FB470(void* x, unsigned int size){ return func_0890E7A8(func_088E1918(3), size, 0x23, 0x10, D_089BE520, 0x38F); }
