/* 0x088E1B9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Allocate from a given heap with a given alignment (source D_089BE034, line 291). */
extern "C" void* func_088E1918(int); extern "C" void* func_0890E784(void*, unsigned int, int, int, const char*, int); extern "C" const char D_089BE034[];
extern "C" void* func_088E1B9C(int heap, unsigned int size, int align){ return func_0890E784(func_088E1918(heap), size, 1, align, D_089BE034, 0x123); }
