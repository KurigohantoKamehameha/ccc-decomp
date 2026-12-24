extern "C" int g_VblankCount;
extern "C" int g_FrameVblanks;

extern "C" void Gfx_OnVblank(void)
{
    g_VblankCount++;
    g_FrameVblanks++;
}
