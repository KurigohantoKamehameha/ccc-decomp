/* 0x0890E784 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Heap alloc entry (heap, size, ?, align, file, line) -> func_0890BE04 without the unused third argument. */
extern "C" void* func_0890BE04(void*, unsigned int, int, const char*, int);
extern "C" void* func_0890E784(void* h, unsigned int size, int x, int align, const char* file, int line){ return func_0890BE04(h, size, align, file, line); }
