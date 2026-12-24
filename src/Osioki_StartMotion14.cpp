extern "C" void *g_Osioki;
extern "C" void Osioki_PlayMotion14(void *);

extern "C" void Osioki_StartMotion14(void)
{
    if (g_Osioki)
        Osioki_PlayMotion14(g_Osioki);
}
