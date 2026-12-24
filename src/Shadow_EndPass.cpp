extern "C" {
extern unsigned int g_FrameIndex;
extern int g_ShadowSavedState;
void sceGuDrawBufferList(int, void *, int);
void sceGuScissor(int, int, int, int);
void sceGuViewport(int, int, int, int);
void sceGuDepthBuffer(void *, int);
void sceGuClearColor(int);
void sceGuOffset(int, int);
void Gfx_ResetState(void);
void sceGuSetAllStatus(int);

void Shadow_EndPass(void)
{
    int second = 0;
    void *buf;
    if (g_FrameIndex & 1)
        second = 1;
    buf = 0;
    if (second)
        buf = (void *)0x44000;
    sceGuDrawBufferList(1, buf, 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuViewport(0x620, 0x6F0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuSetAllStatus(g_ShadowSavedState);
}
}
