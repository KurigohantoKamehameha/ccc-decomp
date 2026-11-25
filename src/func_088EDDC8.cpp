/* 0x088EDDC8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Allocates the 64 KB work buffer from the VRAM heap (D_089BE420 = ie2d_prim_filter_psp.cpp, line 41). */
extern "C" void* D_08A29808;
extern "C" const char D_089BE420[];
extern "C" void* func_088E3518(unsigned int, const char*, int);
extern "C" void func_088EDDC8(void){ D_08A29808 = func_088E3518(0x10000, D_089BE420, 0x29); }
