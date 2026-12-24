extern "C" int g_SgPack;
extern "C" int SgPack_Dtor(int, int);

extern "C" void SgPack_Delete(void)
{
    if (g_SgPack == 0) {
        return;
    }
    SgPack_Dtor(g_SgPack, 3);
    g_SgPack = 0;
}
