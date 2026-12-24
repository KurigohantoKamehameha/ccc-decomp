extern "C" void *g_SgPack;
extern "C" int SgPack_IsReady(void *);

extern "C" int SgPack_IsLoaded(void)
{
    if (g_SgPack)
        return SgPack_IsReady(g_SgPack);
    return 0;
}
