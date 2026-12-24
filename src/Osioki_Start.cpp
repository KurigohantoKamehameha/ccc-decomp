extern "C" void *g_Osioki;
extern "C" void Osioki_StartClose(void *);

extern "C" void Osioki_Start(void)
{
    if (g_Osioki)
        Osioki_StartClose(g_Osioki);
}
