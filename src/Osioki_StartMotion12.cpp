extern "C" void *g_Osioki;
extern "C" void Osioki_PlayMotion12(void *);

extern "C" void Osioki_StartMotion12(void)
{
    if (g_Osioki)
        Osioki_PlayMotion12(g_Osioki);
}
