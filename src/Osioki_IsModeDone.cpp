extern "C" void *g_Osioki;
extern "C" int Osioki_GetModeDone(void *);

extern "C" int Osioki_IsModeDone(void)
{
    if (g_Osioki)
        return Osioki_GetModeDone(g_Osioki);
    return 0;
}
