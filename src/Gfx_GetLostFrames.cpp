extern "C" int g_LostFrames;

extern "C" int Gfx_GetLostFrames(void)
{
    return g_LostFrames;
}
