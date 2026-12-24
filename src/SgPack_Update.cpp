extern "C" void *g_SgPack;
extern "C" void SgPack_UpdateLoad(void *);

extern "C" void SgPack_Update(void)
{
    if (g_SgPack)
        SgPack_UpdateLoad(g_SgPack);
}
