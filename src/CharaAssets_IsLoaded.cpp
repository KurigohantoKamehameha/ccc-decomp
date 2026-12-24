extern "C" void *g_CharaAssets;
extern "C" int CharaAssets_IsReady(void *);

extern "C" int CharaAssets_IsLoaded(void)
{
    if (g_CharaAssets)
        return CharaAssets_IsReady(g_CharaAssets);
    return 0;
}
