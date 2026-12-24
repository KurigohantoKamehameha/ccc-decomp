extern "C" void *g_CharaAssets;
extern "C" void CharaAssets_FreeAll(void *);

extern "C" void CharaAssets_Free(void)
{
    if (g_CharaAssets)
        CharaAssets_FreeAll(g_CharaAssets);
}
