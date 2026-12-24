extern "C" void *g_FieldScene;
extern "C" void FieldScene_Close(void *);

extern "C" void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        FieldScene_Close(g_FieldScene);
}
