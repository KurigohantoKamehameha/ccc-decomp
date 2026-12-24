extern "C" void *g_MainMenuPacks;
extern "C" int MainMenuPacks_GetPartnerId(void *);

extern "C" int MainMenuPacks_GetPartnerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPartnerId(g_MainMenuPacks);
    return -1;
}
