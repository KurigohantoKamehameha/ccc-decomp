extern "C" int g_FieldScene;
extern "C" int FieldScene_IsClosed(int);

extern "C" int FieldScene_UpdateClose(void)
{
    int r0 = FieldScene_IsClosed(g_FieldScene);
    return r0;
}
