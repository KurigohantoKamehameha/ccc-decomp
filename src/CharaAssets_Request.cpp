extern "C" void *g_CharaAssets;
extern "C" int CharaAssets_Release(void *);

extern "C" int CharaAssets_Request(void)
{
    if (g_CharaAssets)
        return CharaAssets_Release(g_CharaAssets);
    return 0;
}
