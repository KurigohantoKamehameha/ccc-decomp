extern "C" void *g_Osioki;
extern "C" void Osioki_DeleteEffect(void *);

extern "C" void Osioki_EndEffect(void)
{
    if (g_Osioki)
        Osioki_DeleteEffect(g_Osioki);
}
