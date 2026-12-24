extern "C" int g_BgField;
extern "C" int BgField_Dtor(int, int);

extern "C" void BgField_DestroyInstance(void)
{
    if (!(g_BgField == 0)) {
        BgField_Dtor(g_BgField, 0x3);
        g_BgField = 0;
    }
    g_BgField = 0;
    return;
}
