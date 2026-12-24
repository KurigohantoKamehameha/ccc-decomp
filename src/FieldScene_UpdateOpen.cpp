extern "C" void *g_FieldScene;
extern "C" int FieldScene_IsOpen(void *);

extern "C" int FieldScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_FieldScene)
        return FieldScene_IsOpen(g_FieldScene);
    return 0;
}
