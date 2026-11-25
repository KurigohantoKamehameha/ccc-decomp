/* 0x0890E7A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Heap alloc from the top (heap, size, ?, align, file, line) -> func_0890BFF0. */
extern "C" void* func_0890BFF0(void*, unsigned int, int, const char*, int);
extern "C" void* func_0890E7A8(void* h, unsigned int size, int x, int align, const char* file, int line){ return func_0890BFF0(h, size, align, file, line); }
