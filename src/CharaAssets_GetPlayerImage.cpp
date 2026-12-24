extern "C" void *g_CharaAssets;
extern "C" int CharaAssets_GetPlayerId(void *);

extern "C" int CharaAssets_GetPlayerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPlayerId(g_CharaAssets);
    return -1;
}
