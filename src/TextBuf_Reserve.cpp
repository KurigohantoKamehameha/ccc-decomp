extern "C" char *g_GfxCmdBuffer;
extern "C" int g_GfxCmdBufferUsed;
extern "C" int g_GfxCmdBufferSize;

extern "C" char *TextBuf_Reserve(int n)
{
    n = (n + 3) & ~3;
    if (g_GfxCmdBufferUsed + n < g_GfxCmdBufferSize)
        return g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    return 0;
}
