extern "C" int g_LostFrames;

extern "C" void Gfx_ClearLostFrames(void)
{
    g_LostFrames = 0;
}
