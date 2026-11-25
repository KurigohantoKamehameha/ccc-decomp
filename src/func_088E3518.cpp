/* 0x088E3518 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * VRAM heap alloc with caller file/line. */
extern "C" {
extern char D_08B67270[]; extern char D_FFFFF[]; void* func_0890E784(void*, unsigned int, int, int, const char*, int);
void* func_088E3518(unsigned int size, const char* file, int line){ return func_0890E784(D_08B67270, size, (int)D_FFFFF, 0x10, file, line); }
}
