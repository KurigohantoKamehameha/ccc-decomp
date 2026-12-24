extern "C" void *g_CharaAssets;
extern "C" int CharaAssets_GetPartnerId(void *);

extern "C" int CharaAssets_GetPartnerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPartnerId(g_CharaAssets);
    return -1;
}
