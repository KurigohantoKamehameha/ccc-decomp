extern "C" void *g_FieldScene;
extern "C" void FieldScene_Close(void *);

extern "C" void FieldScene_CloseCurrent(void)
{
    if (g_FieldScene)
        FieldScene_Close(g_FieldScene);
}
