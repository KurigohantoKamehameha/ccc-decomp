extern "C" void *g_Osioki;
extern "C" void Osioki_ToggleLayoutFlags(void *, unsigned char);

extern "C" void Osioki_ShowLayouts(unsigned char a)
{
    if (g_Osioki)
        Osioki_ToggleLayoutFlags(g_Osioki, a);
}
