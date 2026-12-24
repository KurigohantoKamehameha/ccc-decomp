extern "C" {
void sceGuSwapBuffers(void);
extern int g_FrameIndex;

void Gfx_SwapBuffers(void)
{
    sceGuSwapBuffers();
    g_FrameIndex++;
}
}
