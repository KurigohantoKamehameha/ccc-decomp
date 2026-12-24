extern "C" void *g_FieldScene;
extern "C" void FieldScene_Open(void *);

extern "C" void FieldScene_OpenCurrent(void)
{
    if (g_FieldScene)
        FieldScene_Open(g_FieldScene);
}
