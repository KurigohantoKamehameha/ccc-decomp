extern "C" void *g_FieldScene;
extern "C" int FieldScene_IsOpen(void *);

extern "C" int FieldScene_UpdateOpen(void)
{
    if (g_FieldScene)
        return FieldScene_IsOpen(g_FieldScene);
    return 0;
}
