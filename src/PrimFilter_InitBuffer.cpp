extern "C" void *g_PrimFilterBuffer;
extern "C" const char D_089BE420[];
extern "C" void *Edram_New(unsigned int, const char *, int);

extern "C" void PrimFilter_InitBuffer(void)
{
    g_PrimFilterBuffer = Edram_New(0x10000, D_089BE420, 0x29);
}
