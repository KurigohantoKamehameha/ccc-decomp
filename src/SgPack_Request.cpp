extern "C" void *g_SgPack;
extern "C" int SgPack_StartLoad(void *);

extern "C" int SgPack_Request(void)
{
    if (g_SgPack)
        return SgPack_StartLoad(g_SgPack);
    return 0;
}
