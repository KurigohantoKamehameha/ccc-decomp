extern "C" void *g_SgPack;
extern "C" int SgPack_GetImageId(void *);

extern "C" int SgPack_GetImage(void)
{
    if (g_SgPack)
        return SgPack_GetImageId(g_SgPack);
    return -1;
}
