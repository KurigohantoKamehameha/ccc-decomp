extern "C" void *g_CharaAssets;
extern "C" void CharaAssets_UpdateLoad(void *);

extern "C" void CharaAssets_Update(void)
{
    if (g_CharaAssets)
        CharaAssets_UpdateLoad(g_CharaAssets);
}
