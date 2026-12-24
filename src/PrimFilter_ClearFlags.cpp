extern "C" unsigned int g_PrimFilterFlags;

extern "C" void PrimFilter_ClearFlags(unsigned int m)
{
    g_PrimFilterFlags &= ~m;
}
