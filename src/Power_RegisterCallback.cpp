extern "C" char D_089BE758[];
extern "C" int Debug_CallPrintHook(int, int, void *);
extern "C" int sceKernelCreateCallback(const char *, int (*)(int, int, void *), void *);
extern "C" int scePowerRegisterCallback(int, int);
extern "C" int D_08A29A18;
extern "C" int D_08A29A1C;
extern "C" void *g_DebugPrintHook;

extern "C" int Power_RegisterCallback(void)
{
    D_08A29A18 = sceKernelCreateCallback(D_089BE758, Debug_CallPrintHook, 0);
    if (D_08A29A18 <= 0)
        return 0;
    D_08A29A1C = scePowerRegisterCallback(-1, D_08A29A18);
    if (D_08A29A1C < 0)
        return 0;
    g_DebugPrintHook = 0;
    return 1;
}
