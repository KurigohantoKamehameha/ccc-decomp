extern "C" int g_MainDrawBuffer[];
extern "C" int *g_MainDrawQueue;
extern "C" void RenderQueue_Run(int *);

extern "C" void RenderQueue_Flush(void)
{
    int *b = g_MainDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = b;
    b[0] = 0;
}
