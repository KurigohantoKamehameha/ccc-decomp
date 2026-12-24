extern "C" unsigned int g_PrimFilterFlags;

extern "C" void PrimFilter_SetFlags(unsigned int m)
{
    g_PrimFilterFlags = m | g_PrimFilterFlags;
}
