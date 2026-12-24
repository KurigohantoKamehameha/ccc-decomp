extern "C" int g_CharaAssets;
extern "C" int CharaAssets_Dtor(int, int);

extern "C" void CharaAssets_Delete(void)
{
    if (g_CharaAssets == 0) {
        return;
    }
    CharaAssets_Dtor(g_CharaAssets, 3);
    g_CharaAssets = 0;
}
