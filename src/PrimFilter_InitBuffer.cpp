extern "C" void* D_08A29808;
extern "C" const char D_089BE420[];
extern "C" void* Edram_New(unsigned int, const char*, int);
extern "C" void PrimFilter_InitBuffer(void){ D_08A29808 = Edram_New(0x10000, D_089BE420, 0x29); }
