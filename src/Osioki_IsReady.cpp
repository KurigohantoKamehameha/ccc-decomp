extern "C" int g_Osioki;
extern "C" char Osioki_UpdateMain_method[];
extern "C" int Osioki_IsState(int, void *);

extern "C" int Osioki_IsReady(void)
{
    if (g_Osioki == 0) {
        return 0;
    }
    int result = Osioki_IsState((g_Osioki + 764), (&Osioki_UpdateMain_method));
    return result;
}
